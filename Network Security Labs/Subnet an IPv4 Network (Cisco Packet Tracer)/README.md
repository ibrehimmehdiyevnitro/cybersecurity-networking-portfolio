# Subnet an IPv4 Network (Cisco Packet Tracer)

**Author:** Ibrahim Mehdiyev · Lab 10-01

Fixed-length subnetting of `192.168.0.0/24`, device configuration and connectivity testing.

## Requirements
- LAN-A: at least 50 hosts
- LAN-B: at least 40 hosts
- At least 2 spare subnets
- Same mask for every subnet (no VLSM)

## Mask analysis

| Prefix | Mask | Subnets | Hosts per subnet |
|---|---|---|---|
| /25 | 255.255.255.128 | 2 | 126 |
| **/26** | **255.255.255.192** | **4** | **62** |
| /27 | 255.255.255.224 | 8 | 30 |
| /28 | 255.255.255.240 | 16 | 14 |
| /29 | 255.255.255.248 | 32 | 6 |
| /30 | 255.255.255.252 | 64 | 2 |

**/26** is the only mask that gives at least 50 hosts and at least 4 subnets.

## Subnets

| Subnet | Use | Host range | Broadcast |
|---|---|---|---|
| 192.168.0.0/26 | LAN-A | .1 – .62 | .63 |
| 192.168.0.64/26 | LAN-B | .65 – .126 | .127 |
| 192.168.0.128/26 | spare | .129 – .190 | .191 |
| 192.168.0.192/26 | spare | .193 – .254 | .255 |

## Addressing plan

| Device | LAN-A | LAN-B |
|---|---|---|
| Router interface (gateway) | 192.168.0.1 | 192.168.0.65 |
| Switch (VLAN 1) | 192.168.0.2 | 192.168.0.66 |
| PC | 192.168.0.62 | 192.168.0.126 |

CustomerRouter S0/1/0: `209.165.201.2/30`

## Connectivity tests

PC-A to its gateway:

![PC-A to gateway](screenshots/pca-to-gateway.png)

PC-B to its gateway:

![PC-B to gateway](screenshots/pcb-to-gateway.png)

PC-B to PC-A:

![PC-B to PC-A](screenshots/pcb-to-pca.png)

## Console password
The router asks for a password on console access.

![console password](screenshots/router-console-password.png)

