 VLAN Security & Mitigation

This repository contains the report and configuration details for **Lab 24-01** in network security. The lab explores common VLAN attacks (DTP and Double-Tagging / VLAN Hopping) and implements defense mechanisms to mitigate them.

## Table of Contents
- [Lab Objectives](#lab-objectives)
- [Technologies Used](#technologies-used)
- [Security Measures Implemented](#security-measures-implemented)
- [Files](#files)

## Lab Objectives
- Prevent Dynamic Trunking Protocol (DTP) negotiation on switch ports.
- Change the Native VLAN to mitigate double-tagging attack risks.
- Disable unused switch ports and assign them to a secure/parking VLAN.
- Secure the network using Port Security and Access Control Lists (ACLs).

## Technologies Used
- **Protocols:** 802.1Q, DTP (Dynamic Trunking Protocol), VLAN
- **Security Mechanisms:** Switchport Nonegotiate, Native VLAN Hardening, Port Security, ACL

## Security Measures Implemented

### 1. Disabling DTP
To stop dynamic trunk negotiation on trunk ports:
```cisco
Switch(config-if)# switchport mode trunk
Switch(config-if)# switchport nonegotiate
