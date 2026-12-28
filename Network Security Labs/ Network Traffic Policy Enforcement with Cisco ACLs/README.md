# Network Traffic Policy Enforcement with Cisco ACLs (Lab 25-01)

![Cisco Packet Tracer](https://img.shields.io/badge/Tool-Cisco%20Packet%20Tracer-blue)
![Networking](https://img.shields.io/badge/Topic-Standard%20%26%20Extended%20ACLs-green)
![Security](https://img.shields.io/badge/Focus-Network%20Security-red)

## 📌 Project Overview
This lab demonstrates how to translate a written corporate security policy into **Standard** and **Extended Access Control Lists (ACLs)** on a Cisco 2911 ISR router without adding new hardware. The network consists of three isolated LAN segments: **Admin**, **Sales**, and **Server (SRV1)**.

The primary goal is to restrict remote router management strictly to administrators and enforce granular Layer 3/4 traffic filtering for the Sales department.

---

## 🏗️ Network Topology & Addressing

| Device | Interface | IP Address / Mask | Role |
| :--- | :--- | :--- | :--- |
| **R1** | G0/0 | 192.168.10.1 /24 | Admin LAN Gateway |
| **R1** | G0/1 | 192.168.20.1 /24 | Sales LAN Gateway |
| **R1** | G0/2 | 192.168.30.1 /24 | Server LAN Gateway |
| **PC-A1** | NIC | 192.168.10.10 /24 | Admin Workstation (Trusted) |
| **PC-S1** | NIC | 192.168.20.10 /24 | Sales Host (**Untrusted**) |
| **PC-S2** | NIC | 192.168.20.11 /24 | Sales Host (Normal) |
| **SRV1** | NIC | 192.168.30.5 /24 | Company Web/File Server (HTTP/HTTPS) |

---

## 🛡️ Security Policy Rules
1. **Remote Management:** Only the Admin LAN (`192.168.10.0/24`) is allowed to SSH into router R1.
2. **Web Access:** Normal Sales hosts may access SRV1 on **HTTP (80)** and **HTTPS (443)** only.
3. **Untrusted Host Isolation:** `PC-S1` (`192.168.20.10`) is completely blocked from reaching SRV1.
4. **Restricted Services:** No Sales host may Telnet, SSH, or ICMP ping SRV1.
5. **Admin Access:** Admin LAN maintains full, unrestricted access to SRV1.
6. **Default Rule:** All other inter-LAN traffic remains permitted.

---

## ⚙️ Implementation & Configuration

### Part 1: Baseline Connectivity
Before applying any filters, full baseline connectivity was verified:
* `PC-S2` successfully pinged `SRV1` (`192.168.30.5`) and `PC-A1` (`192.168.10.10`).
* `PC-A1` successfully initiated an SSH session to R1 (`192.168.20.1`).

### Part 2: Securing Remote Management (Standard ACL)
A standard ACL (`access-list 10`) was created to filter by source IP and applied inbound on the VTY lines (`0 4`):

```cisco
R1(config)# access-list 10 remark ADMIN-ONLY MGMT
R1(config)# access-list 10 permit 192.168.10.0 0.0.0.255
R1(config)# line vty 0 4
R1(config-line)# access-class 10 in
R1(config-line)# login local
R1(config-line)# end
