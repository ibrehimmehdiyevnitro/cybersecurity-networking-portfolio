# Wireshark TCP Analysis (Labs 14 and 15)

**Author:** Ibrahim Mehdiyev

- [Lab 14: handshake and teardown](#lab-14-three-way-handshake-and-teardown)
- [Lab 15: sequence numbers, RTT, windows and throughput](#lab-15-analysis-of-a-file-transfer)

## Lab 14: three-way handshake and teardown

A TCP session to `www.google.com` opened with `telnet www.google.com 80` and captured live. Filter: `tcp.port == 80`.

Telnet uses TCP; this session uses destination port 80.

| | SYN (frame 240) | SYN-ACK (frame 241) | ACK (frame 242) |
|---|---|---|---|
| Source | 192.168.100.109:13459 (PC) | 142.251.156.119:80 (Google) | 192.168.100.109:13459 (PC) |
| Source MAC | 94:bb:43:77:6f:11 (PC) | 68:e2:09:d0:c3:a7 (gateway) | 94:bb:43:77:6f:11 (PC) |
| Destination MAC | 68:e2:09:d0:c3:a7 (gateway) | 94:bb:43:77:6f:11 (PC) | 68:e2:09:d0:c3:a7 (gateway) |
| Relative seq / ack | 0 / – | 0 / 1 | 1 / 1 |
| Raw seq | 837889692 | 3412576284 | 837889693 |
| Raw ack | – | 837889693 | 3412576285 |
| Flags | SYN (0x002) | SYN, ACK (0x012) | ACK (0x010) |

- Source port 13459 is an ephemeral port, assigned dynamically by the operating system.
- Each acknowledgment number is the other side’s sequence number + 1, because SYN consumes one sequence number.
- **Teardown:** three packets (frames 501, 503, 504). The PC sent the first FIN; frame 503 combines the server’s ACK and FIN.

![SYN sequence](screenshots/14-syn-seq.png)
![SYN flags](screenshots/14-syn-flags.png)
![SYN-ACK sequence](screenshots/14-synack-seq.png)
![SYN-ACK flags](screenshots/14-synack-flags.png)
![ACK sequence](screenshots/14-ack-seq.png)
![ACK flags](screenshots/14-ack-flags.png)

<details><summary>MAC, IP and port details</summary>

![](screenshots/14-syn-mac.png)
![](screenshots/14-syn-ip.png)
![](screenshots/14-synack-mac.png)
![](screenshots/14-ack-mac.png)
![](screenshots/14-ack-ports.png)

</details>

## Lab 15: analysis of a file transfer

A client uploads a file to `gaia.cs.umass.edu`.

**1–2. Endpoints:** client `192.168.1.102:1161`, server `128.119.245.12:80`.

![endpoints](screenshots/15-endpoints.png)

**3. SYN:** relative sequence number 0 (raw 232129012). The SYN flag is set and ACK is not.

![SYN](screenshots/15-syn.png)

**4. SYN-ACK:** sequence 0 (raw 883061785), acknowledgment 1 (raw 232129013), which is the client’s initial sequence number + 1. SYN and ACK flags are set.

![SYN-ACK](screenshots/15-synack.png)

**5. HTTP POST:** packet 4, relative sequence number 1 (raw 232129013). Filter: `tcp contains "POST"`.

![POST](screenshots/15-post.png)

**6–7. First six data segments**

| Packet | Seq | Length (bytes) | Sent (s) | ACK packet | ACK received (s) | RTT (ms) |
|---|---|---|---|---|---|---|
| 4 | 1 | 565 | 0.026477 | 6 | 0.053937 | 27.46 |
| 5 | 566 | 1460 | 0.041737 | 9 | 0.077294 | 35.56 |
| 7 | 2026 | 1460 | 0.054026 | 12 | 0.124085 | 70.06 |
| 8 | 3486 | 1460 | 0.054690 | 14 | 0.169118 | 114.43 |
| 10 | 4946 | 1460 | 0.077405 | 15 | 0.217299 | 139.89 |
| 11 | 6406 | 1460 | 0.078157 | 16 | 0.267802 | 189.64 |

**8. Minimum receive window:** 5840 bytes. The window keeps growing, so the receiver does not throttle the sender.

**9. Retransmissions:** none. No data sequence number repeats, and the retransmission filter returns 0 packets.

![retransmissions](screenshots/15-retransmissions.png)

**10. Data per ACK:** usually 1460 or 2920 bytes. An ACK covering 2920 bytes means the receiver is acknowledging every other segment (delayed ACK).

![ACKs](screenshots/15-acks.png)

**11. Throughput:** 164090 bytes acknowledged ÷ (5.455830 − 0.026477) s ≈ **30.2 KB/s ≈ 242 kbit/s**.

![throughput](screenshots/15-throughput.png)

---
The capture file and lab handouts are course materials and are not included.

