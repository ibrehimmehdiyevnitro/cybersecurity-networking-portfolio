# ARP Spoofing & Man-in-the-Middle Analysis (Lab 22-01)

Investigating a lab capture (4,066 packets, about 59 seconds) to find an ARP poisoning attack and what it leaked.

**Author:** Ibrahim Mehdiyev  
**Tool:** Wireshark

## Summary

| Role | IP | MAC |
|---|---|---|
| Victim (STUDENT-PC) | 192.168.1.104 | 08:00:27:aa:11:04 |
| Gateway / DNS | 192.168.1.1 | 08:00:27:5e:01:7c |
| Attacker | not identified | 08:00:27:2d:f8:5a |

From frame 1191 (14.8 s) the attacker claims both the gateway's and the victim's IP addresses. The victim's HTTP login is then sent to the attacker's MAC.

## Part A: Normal ARP (`arp`)

1. 192.168.1.1 maps to `08:00:27:5e:01:7c`, the real gateway.
2. Each request gets exactly one reply in the early phase.
3. One request, one reply and a stable mapping is the baseline. An unexpected change or unsolicited replies may indicate poisoning.

## Part B: The poisoning (`arp.opcode == 2`)

4. The attacker's MAC is `08:00:27:2d:f8:5a`.
5. It also claims 192.168.1.104 (the victim). One MAC claiming both ends of the connection points to a man-in-the-middle attempt.
6. The forged replies repeat every 2 seconds (about 14.8 s to 44.9 s). They are unsolicited: no request asked for them.
7. `arp.duplicate-address-detected` reports duplicate use of 192.168.1.1 and 192.168.1.104 from about frame 1191.
8. Before the attack the gateway is at `08:00:27:5e:01:7c`; afterwards the attacker advertises it at `08:00:27:2d:f8:5a`.

## Part C: The leak (`http`, `tls`)

9. The victim's gateway traffic goes to `08:00:27:2d:f8:5a`, so its packets now reach the attacker.
10. The POST request goes to `http://portal.example.az/login`.
11. Follow TCP Stream shows the username and password in cleartext (lab data):

![HTTP POST stream](screenshots/http-post-stream.png)

12. Frame 1594 has destination MAC `08:00:27:2d:f8:5a`. That is the attacker, not the gateway, so the login was delivered to the attacker's machine.
13. TLS contents cannot be read because they are encrypted.

![TLS filter](screenshots/tls-filter.png)
![TLS record](screenshots/tls-record.png)

## Part D: Detection and defence

14. Evidence: (a) from frame 1191 one MAC claims both 192.168.1.1 and 192.168.1.104; (b) the POST in frame 1594 is sent to the attacker's MAC.
15. **Dynamic ARP Inspection (DAI)** drops forged ARP packets. It relies on the DHCP Snooping binding table, or ARP ACLs for static addresses.
16. The HTTP login was sent in plaintext, while HTTPS encrypted application data with TLS.

## Reflection

17. The attacker could log in to the portal and impersonate the victim.
18. At the access port: DAI and DHCP Snooping. To protect data even if ARP is poisoned: HTTPS with proper certificate validation.

