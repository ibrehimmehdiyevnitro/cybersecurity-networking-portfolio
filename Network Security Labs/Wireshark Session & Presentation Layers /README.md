# Wireshark Session & Presentation Layers (Lab)

Following TCP streams to see how sessions are opened and closed (OSI Layer 5) and how data is encoded, compressed and encrypted (Layer 6).

**Author:** Ibrahim Mehdiyev  
**Tool:** Wireshark

![TCP conversations](screenshots/tcp-conversations.png)

## Part A: Session layer

| Item | tcp.stream 0 | tcp.stream 1 |
|---|---|---|
| Endpoints | 10.10.10.25:50300 ↔ 203.0.113.10:80 | 10.10.10.25:50301 ↔ 203.0.113.20:443 |
| Open (SYN, SYN-ACK, ACK) | 3, 4, 5 | 15, 16, 17 |
| Application protocol | HTTP | HTTPS (HTTP over TLS 1.2) |
| Close | 12, 13 (FIN-ACK), 14 (ACK) | 34, 35 (FIN-ACK), 36 (ACK) |

In stream 0 the capture does not show the client's final ACK of the server's FIN.

## Part B: Presentation layer

| Item | Finding |
|---|---|
| Human-readable payload? | Stream 0: HTTP headers are readable, and the body is readable after decompression. Stream 1: application data is encrypted. |
| Encoding / format | HTML, `Content-Type: text/html; charset=utf-8` |
| Compression | `Content-Encoding: gzip`, 301 bytes compressed, 454 bytes decompressed |
| Where encryption begins | Handshake starts at frame 18; first encrypted record is in frame 22 (Finished, after Change Cipher Spec); first application data is in frame 26 |

## Frame-by-frame analysis

| Frame | Description |
|---|---|
| 1 | DNS query from 10.10.10.25:51515 to 10.10.10.1:53 |
| 2 | DNS response: `www.cyberpro.local` is 203.0.113.10 |
| 3–5 | TCP three-way handshake (stream 0) |
| 6 | `GET / HTTP/1.1` with `Accept-Encoding: gzip`, `Connection: close`, `Host: 127.0.0.1:8080` (differs from the destination IP) |
| 7 | Server ACKs the request |
| 8 | HTTP `200 OK` headers (223 bytes) |
| 9 | Client ACK |
| 10 | gzip-compressed HTML body (301 bytes) |
| 11 | Client ACK |
| 12–14 | Connection teardown (stream 0) |
| 15–17 | TCP three-way handshake (stream 1) |
| 18 | TLS ClientHello (cleartext) |
| 19 | Server ACK |
| 20 | ServerHello, Certificate, ServerKeyExchange, ServerHelloDone |
| 21 | Client ACK |
| 22 | ClientKeyExchange, Change Cipher Spec, encrypted Finished |
| 23 | Server ACK |
| 24 | New Session Ticket, Change Cipher Spec, encrypted Finished |
| 25 | Client ACK |
| 26–27 | Encrypted application data from the client, then ACK |
| 28–29 | Encrypted application data from the server (4,991 bytes TCP payload), then ACK |
| 30–31 | Encrypted TLS alert from the server, then ACK |
| 32–33 | Encrypted TLS alert from the client, then ACK |
| 34–36 | Connection teardown (stream 1) |

