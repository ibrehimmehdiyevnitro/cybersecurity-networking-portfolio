# Multi-Node Linux Self-Healing, High Availability and Infrastructure Monitoring System

Individual Operating Systems course project.

A three-VM Linux lab that detects stopped or frozen applications, restarts them, fails HTTP traffic over to a backup server and monitors all nodes.

![System architecture](images/image1.png)

## Nodes

| VM | OS | IP | Role |
|---|---|---|---|
| VM1 | Ubuntu Server 26.04.1 LTS | 192.168.56.101 | Primary application server |
| VM2 | openSUSE Leap 16.1 | 192.168.56.102 | Self-healing monitor, HAProxy, Prometheus, Grafana |
| VM3 | Rocky Linux 10.3 | 192.168.56.103 | Backup application server |

## Features

- Self-healing with Python, SSH and systemd
- Heartbeat-based freeze detection
- HTTP failover and failback with HAProxy
- CPU (50%) and memory (256 MiB) limits with cgroups, including an OOM test
- Monitoring with Prometheus, Node Exporter and Grafana
- SSH keys, restricted sudo, firewall rules and SELinux

## Documentation

- [Full report (Markdown)](docs/REPORT.md)
- [Original report (Word)](report/FINAL_PROJECT_REPORT_for_OS.docx)

