# Layer 2 Switch Hardening (Lab 23-01)

Hardening a Cisco 2960 access switch in Packet Tracer against a rogue DHCP server, a rogue switch and ARP spoofing.

**Author:** Ibrahim Mehdiyev  
**File:** [`Lab_23-01.pka`](Lab_23-01.pka)

![Topology](screenshots/topology.png)

| Device | S1 port | Role |
|---|---|---|
| R1 (192.168.10.1) | G0/1 | Real DHCP server and gateway (trusted) |
| PC1, PC2 | F0/2, F0/3 | DHCP clients |
| Rogue DHCP (192.168.10.250) | F0/4 | Attacker |
| Rogue switch | F0/5 | Attacker |
| Unused | F0/6–24 | Shut down, VLAN 999 |

## 1. Baseline
Before hardening, PC1 got 192.168.10.11 with default gateway **192.168.10.250**: the rogue DHCP server answered. Nothing on the factory-default switch stopped it.

![Baseline](screenshots/baseline-pc1.png)

## 2. Disable unused ports
```
interface range f0/6 - 24
 shutdown
 switchport access vlan 999
```
The ports report *administratively down*. VLAN 999 is an unused VLAN, so a re-enabled port does not land in a working network. A device plugged into F0/10 gets no link.

## 3. Port security
```
interface range f0/2 - 5
 switchport mode access
 switchport port-security
 switchport port-security maximum 2
 switchport port-security mac-address sticky
 switchport port-security violation restrict
```
`restrict` drops frames from extra MACs, counts and logs the violation, and keeps the port up. Port security does not stop a spoofed copy of an allowed MAC; that needs stronger controls such as 802.1X.

![Configuration](screenshots/port-security-config.png)
![Sticky MAC](screenshots/port-security-sticky.png)

## 4. DHCP snooping
```
ip dhcp snooping
ip dhcp snooping vlan 10
no ip dhcp snooping information option
interface g0/1
 ip dhcp snooping trust
interface range f0/2 - 24
 ip dhcp snooping limit rate 15
```
After release/renew both PCs get gateway 192.168.10.1. Server messages from the untrusted F0/4 are dropped. The binding table records MAC address, IP address, VLAN and interface (plus lease time and type).

![PC1 renew](screenshots/pc1-renew.png)
![PC2 renew](screenshots/pc2-renew.png)
![Bindings](screenshots/snooping-bindings.png)

## 5. Dynamic ARP Inspection
```
ip arp inspection vlan 10
ip arp inspection validate src-mac dst-mac ip
interface g0/1
 ip arp inspection trust
```
DAI checks ARP packets against the snooping binding table, so snooping must run first. Only the R1 uplink (G0/1) is trusted.

![DAI](screenshots/arp-inspection.png)
![Trust state](screenshots/arp-trust.png)

## 6. PortFast and BPDU guard
```
interface range f0/2 - 24
 spanning-tree portfast
 spanning-tree bpduguard enable
```
F0/5 goes to **err-disabled** when the rogue switch sends a BPDU. PortFast is safe on end-host ports, but on switch links it can create loops. Without BPDU guard a priority-0 rogue switch could become root bridge. (`errdisable recovery cause bpduguard` was rejected by Packet Tracer.)

![Interface status](screenshots/interfaces-status.png)
![STP BPDU](screenshots/stp-bpdu.png)

## Test results

| Test | Result |
|---|---|
| PC1 release/renew | Lease with R1 as gateway |
| Rogue DHCP offer | Not accepted: PCs get R1 as gateway |
| Third MAC on F0/2 | Not tested (the activity did not permit adding a device) |
| Unused F0/10 | Port shown as disabled; no device plugged in |
| Rogue switch on F0/5 | Err-disabled |
| Spoofed ARP | Not tested |

