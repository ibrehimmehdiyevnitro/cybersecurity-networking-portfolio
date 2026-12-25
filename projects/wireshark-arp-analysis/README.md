# Lab 11: Detecting ARP Spoofing with Wireshark

**Author:** Ibrahim Mehdiyev

Analysis of a packet capture in which two MAC addresses claim the same IP address.

## Answers

### 1. Source MAC address in packet 11

`PcsCompu_5e:01:7c` (`08:00:27:5e:01:7c`)

![Sender MAC](images/sender-mac.png)

### 2. IP address requested by that host

`192.168.1.105`

![ARP request](images/arp-request.png)

### 3. Gateway IP in the same packet

Sender IP address: `192.168.1.1`

![Sender IP](images/sender-ip.png)

### 4. Filter: all ARP packets from 192.168.1.1

Display filter: `arp.src.proto_ipv4 == 192.168.1.1`

### 5. Filter: ARP replies from 192.168.1.1

Display filter: `arp.opcode == 2 && arp.src.proto_ipv4 == 192.168.1.1`

### 6. Wireshark warning

Wireshark "Duplicate IP address configured" warning:

![Duplicate IP warning](images/duplicate-ip-warning.png)

### 7. Duplicated IP address

`192.168.1.1`

### 8. Role of that IP address

Default gateway

### 9. Assessment of the network

Our network may be experiencing an ARP spoofing attack. Multiple devices may be claiming the same IP address `192.168.1.1`, potentially allowing an attacker to impersonate the default gateway and intercept or manipulate network traffic.

### 10. MAC addresses claiming the gateway IP

`08:00:27:5e:01:7c` and `08:00:27:2d:f8:5a`

### 11. Identifying the real gateway

Most likely `08:00:27:5e:01:7c`: it uses `192.168.1.1` in packet 11, and `08:00:27:2d:f8:5a` later sends ARP replies claiming the same IP address, which is consistent with ARP spoofing. The capture order alone is not proof; the address should be confirmed against the router itself.

[Original submission (PDF)](report/lab11.pdf)
