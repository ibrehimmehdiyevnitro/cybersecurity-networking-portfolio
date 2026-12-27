# Wireshark: IP Filtering Lab

**Author:** Ibrahim Mehdiyev · Lesson 08, Lab 01

Filtering captured traffic by IP address in Wireshark: single address, direction (source/destination) and ranges.

## Filters used

| Purpose | Display filter |
|---|---|
| Traffic to or from a host | `ip.addr == 23.227.38.74` |
| Sources inside a range | `ip.src >= 172.16.0.0 && ip.src <= 172.16.255.255` |
| Packets sent by a host | `ip.src == 172.217.22.46` |
| TCP only | `tcp` |

## Results

### 1. Which site belongs to 23.227.38.74?
**zurmarket.co.il** (from my own live capture)

![zurmarket capture](screenshots/q1-zurmarket.png)

### 2. Lowest source IP in 172.16.0.0 – 172.16.255.255
**172.16.0.60**

`172.16.0.1` also shows up in the address statistics below, but only as a destination. The “All Addresses” view counts both directions; use “Source and Destination Addresses” to separate them.

![range filter](screenshots/q2-range.png)

### 3. How many packets passed from 172.217.22.46?
**320** packets sent by this address (`ip.src`). In total, 680 packets go to or from it (`ip.addr`): 320 sent, 360 received.

![packet count](screenshots/q3-packet-count.png)

### 4. First source IP to use TCP
**107.20.254.104** (packet 97)

![first TCP](screenshots/q4-first-tcp.png)

---
The capture file and lab handout are course materials and are not included.

