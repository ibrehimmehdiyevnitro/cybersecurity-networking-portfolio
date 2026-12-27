# ICMP Lab: Network Diagnostics with ping

**Author:** Ibrahim Mehdiyev · Lab 12-01

Gathering information about the path to `google.com` using only Windows `ping` options, one echo request at a time (`-n 1`).

## Results

| Question | Command | Answer |
|---|---|---|
| IP of google.com | `ping -n 1 google.com` | 142.251.208.110 |
| Latency | `ping -n 1 google.com` | 42 ms (TTL=111) |
| Router IP | `ping -n 1 -i 1 google.com` | 192.168.100.1 |
| First three hops | `ping -n 1 -i <1–3> google.com` | 192.168.100.1 → 10.135.67.254 → 10.8.20.30 |
| MTU | `ping -n 1 -f -l 1472 google.com` | 1500 bytes passes (1472 data + 20 IP + 8 ICMP) |

## Screenshots

### IP address and latency
![basic ping](screenshots/ping-basic.png)

### Hops, using TTL
![TTL hops](screenshots/ping-ttl-hops.png)

### MTU test with Don’t Fragment
![MTU test](screenshots/ping-mtu.png)

