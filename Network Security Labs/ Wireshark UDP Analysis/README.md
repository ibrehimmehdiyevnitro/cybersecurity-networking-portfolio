# Wireshark UDP Analysis (Lab)

Capturing and analysing UDP traffic (DHCP and DNS) with Wireshark.

**Author:** Ibrahim Mehdiyev

## Tools
Windows PC, Wireshark, Command Prompt

## Part 1: Capturing UDP traffic
With Wireshark capturing:

```
ipconfig /renew
ipconfig /flushdns
nslookup 8.8.8.8
```

## Part 2: DHCP analysis

**1. Transport protocol.** DHCP uses UDP. A client has no IP address yet, so it relies on broadcast messages without setting up a connection first.

**2. Display filter:** `dhcp`

![DHCP filter](screenshots/dhcp-filter.png)

**3. DHCP packets captured:** 2

**4. Message types:** DHCP Request, DHCP ACK

**5. Ports in the DHCP ACK:** source 67 (DHCP server), destination 68 (DHCP client). The Request travels the other way, 68 to 67:

![DHCP Request ports](screenshots/dhcp-request-ports.png)

**6. Filter by port:** `udp.port == 67 || udp.port == 68`

## Part 3: DNS analysis

**1. Transport protocol.** DNS normally uses UDP port 53 because it has low overhead and suits short request/response messages. TCP is used for zone transfers and for responses too large for UDP.

**2. Display filter:** `dns`

![DNS filter](screenshots/dns-filter.png)

**3. Standard query ports:** source 60443 (temporary client port), destination 53 (DNS service).

![DNS query ports](screenshots/dns-query-ports.png)

**4. Filter by port:** `udp.port == 53`

**5. Destination MAC of the query:** `68:e2:09:d0:c3:a7`, which belongs to the default gateway (192.168.100.1). Here it is also the DNS server.

![Query MAC](screenshots/dns-query-mac.png)

**6. Why the gateway's MAC for a remote DNS server?** MAC addresses only work within the local network. The frame goes to the default gateway, which forwards the packet toward the server.

**7. DNS server IP:** 192.168.100.1 (destination IP of the standard query)

**8. DNS answer:** for `beacons.gcp.gvt2.com` (HTTPS query), a CNAME to `beacons-handoff.gcp.gvt2.com`. It is in the response packet under *Domain Name System > Answers*.

![DNS response](screenshots/dns-response.png)

**9. Recursion flag:** *Recursion Desired* (RD) set to 1.

![RD flag](screenshots/dns-recursion-flag.png)

**10. Sequence and acknowledgment numbers in UDP?** No. UDP is connectionless and provides no ordering or delivery confirmation, so its header has no such fields.

