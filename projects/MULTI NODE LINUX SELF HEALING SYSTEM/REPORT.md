FINAL PROJECT REPORT

Assigned by Ibrahim Mehdiyev from 692.25ES

# 1.PROJECT TITLE ====\>\>\> Multi-Node Linux Self-Healing, High Availability and Infrastructure Monitoring System

**Course:** Operating Systems

**Project Type:** Individual Course Project

2.  Introduction

Modern IT infrastructures depend on reliable operating systems to manage
processes, allocate hardware resources, maintain network communication,
and ensure continuous service availability. However, unexpected
application failures, resource exhaustion, and network interruptions can
negatively affect system performance and reliability.

This project, titled **“Multi-Node Linux Self-Healing, High Availability
and Infrastructure Monitoring System,”** focuses on developing an
automated Linux infrastructure capable of detecting application
failures, recovering stopped or unresponsive services, and maintaining
HTTP service availability through automatic failover.

The system consists of three Linux virtual machines deployed using
Oracle VirtualBox: **Ubuntu Server, openSUSE Leap, and Rocky Linux**.
Ubuntu operates as the primary application server, Rocky Linux serves as
the backup server, and openSUSE acts as the central monitoring and
management node.

The project integrates several technologies, including **Python,
systemd, SSH, HAProxy, Prometheus, Node Exporter, and Grafana**. These
technologies provide automated service recovery, heartbeat-based failure
detection, high availability, resource management, and centralized
infrastructure monitoring.

**Relevance to Operating Systems:** This project demonstrates essential
operating system concepts such as process and service management, CPU
scheduling, memory allocation, Linux control groups (cgroups), network
communication, access control, and fault recovery. Practical experiments
involving CPU throttling, Out-of-Memory (OOM) handling, systemd service
recovery, and SSH communication failures illustrate how Linux manages
system resources and responds to abnormal operating conditions.

Overall, the project aims to demonstrate how multiple Linux systems can
work together to create a more reliable, automated, and observable
server infrastructure while applying theoretical Operating Systems
concepts in a practical environment.

## 3. Problem Statement

Modern Linux server infrastructures face challenges related to service
availability, application failures, resource consumption, and system
monitoring. Applications may unexpectedly stop, become unresponsive, or
consume excessive CPU and memory resources, causing downtime and reduced
performance.

In traditional environments, administrators often need to manually
identify failures and restart services. Additionally, depending on a
single server creates availability risks because its failure can
interrupt access to applications.

**The main problem addressed by this project is the need for an
automated Linux infrastructure that can recover failed applications,
maintain service availability, manage resources, and provide centralized
monitoring.**

To address these challenges, the project implements three interconnected
Linux virtual machines with the following features:

> **Automatic Self-Healing:** Detects and recovers failed or
> unresponsive applications using Python, SSH, and systemd.
>
> **High Availability:** Uses HAProxy to redirect HTTP traffic from
> Ubuntu to Rocky Linux when the primary backend fails.
>
> **Resource Management:** Applies CPU and memory restrictions using
> Linux control groups (cgroups).
>
> **Centralized Monitoring:** Uses Prometheus, Node Exporter, and
> Grafana to monitor system performance and service status.

The proposed solution aims to reduce manual intervention, improve
service reliability, and demonstrate practical Linux operating system
management techniques.

## 4.Project Objectives

The main objective of this project is to design and implement a
**Multi-Node Linux Self-Healing, High Availability and Infrastructure
Monitoring System** that automatically detects application failures,
restores services, manages resources, and improves service availability.

### Main Objectives

> **Deploy Multiple Linux Systems:** Install Ubuntu Server, openSUSE
> Leap, and Rocky Linux in Oracle VirtualBox and configure communication
> through a Host-Only Network.
>
> **Implement Automatic Self-Healing:** Develop a Python monitoring
> system that detects failed services and automatically restarts them
> using SSH and systemd.
>
> **Implement Heartbeat Monitoring:** Detect and recover unresponsive
> applications even when their processes remain active.
>
> **Ensure High Availability:** Configure HAProxy to provide automatic
> HTTP failover and failback between Ubuntu and Rocky Linux.
>
> **Manage CPU and Memory Resources:** Apply Linux cgroups to enforce a
> 50% CPU quota and a 256 MiB memory limit, and test OOM handling.
>
> **Implement Centralized Monitoring:** Use Prometheus, Node Exporter,
> and Grafana to monitor system resources, server availability, and
> service states.
>
> **Configure Secure Administration:** Implement SSH key-based
> authentication, restricted sudo permissions, firewall rules, and
> SELinux security policies.
>
> **Evaluate System Performance:** Test automatic recovery, HTTP
> performance, application freezes, CPU throttling, memory restrictions,
> and SSH failures.

### Expected Outcomes

The project is expected to deliver:

> Three interconnected and operational Linux virtual machines.
>
> Automatic detection and recovery of failed applications.
>
> Functional HTTP failover and failback.
>
> Effective CPU and memory resource control.
>
> Centralized monitoring through Grafana.
>
> Secure communication and remote administration.
>
> Practical test results demonstrating system reliability and
> performance.

**Overall, the project aims to demonstrate the practical application of
Linux process management, resource allocation, networking, security, and
fault tolerance.**

## 5. Operating System Selection

The project was implemented using three Linux distributions: **Ubuntu
Server 26.04.1 LTS, openSUSE Leap 16.1, and Rocky Linux 10.3**. Each
operating system was installed as a separate virtual machine using
Oracle VirtualBox.

All three systems use a **64-bit (x86_64) architecture** and communicate
through a Host-Only Network.

Different distributions were selected to demonstrate cross-platform
compatibility, centralized administration, service management, and
resource control.

### 5.1. Ubuntu Server — Primary Application Server

> **Version:** 26.04.1 LTS
>
> **Architecture:** x86_64
>
> **Package Manager:** APT
>
> **IP Address:** 192.168.56.101
>
> **Role:** Primary Application Server

**Reason for Selection:**

Ubuntu Server was selected for its stability, extensive documentation,
and support for server applications.

It hosts the monitored Python application (demo-app.service) and the
primary HTTP application (failover-web.service). The central monitoring
system can recover the Python application, while HAProxy uses Ubuntu as
the primary HTTP backend.

### 5.2. openSUSE Leap — Central Monitoring Server

> **Version:** 16.1
>
> **Architecture:** x86_64
>
> **Package Manager:** Zypper
>
> **IP Address:** 192.168.56.102
>
> **Role:** Central Monitoring and Management Server

**Reason for Selection:**

openSUSE was selected for its Linux administration capabilities, systemd
integration, networking tools, and security management features.

It hosts the main infrastructure components:

> **Central Self-Healing Monitor:** Detects and recovers application
> failures.
>
> **HAProxy:** Provides HTTP failover and failback.
>
> **Prometheus:** Collects infrastructure metrics.
>
> **Grafana:** Visualizes resource utilization and service status.
>
> **Node Exporter:** Provides local system metrics.

### 5.3. Rocky Linux — Backup Application Server

> **Version:** 10.3
>
> **Architecture:** x86_64
>
> **Package Manager:** DNF
>
> **IP Address:** 192.168.56.103
>
> **Role:** Backup Application Server

**Reason for Selection:**

Rocky Linux was selected for its enterprise-oriented design,
reliability, and support for Linux resource management mechanisms.

It hosts the backup HTTP application (failover-web.service) and the
monitored Python application (rocky-demo.service).

The demo application was configured with:

> CPUQuota=50% MemoryMax=256M

Rocky Linux was also used to demonstrate CPU throttling, memory
restrictions, OOM Killer behavior, and heartbeat-based recovery.

### 5.4. Justification for Using Multiple Linux Distributions

Using three Linux distributions demonstrates compatibility between
common Linux technologies such as SSH, Python, and systemd.

The distributed architecture separates primary applications, centralized
management, and backup services. It also provides practical experience
with different package managers, networking, security, resource
management, and troubleshooting.

**Overall, the selected operating systems provide a suitable environment
for demonstrating Linux self-healing, high availability, and
infrastructure monitoring.**

## 6. System Requirements and Architecture

The **Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System** was implemented using three Linux
virtual machines running on Oracle VirtualBox.

The architecture separates application hosting, automated recovery, HTTP
failover, and centralized monitoring.

### 6.1. Hardware Requirements

The project was developed on a Windows computer with 16 GB of physical
RAM.

|                         |                           |
|-------------------------|---------------------------|
| **Component**           | **Specification**         |
| Host Operating System   | Microsoft Windows         |
| RAM                     | 16 GB                     |
| Virtualization Platform | Oracle VirtualBox         |
| Architecture            | 64-bit (x86_64)           |
| Virtual Machines        | 3 Linux servers           |
| Network                 | NAT and Host-Only         |
| Storage                 | Virtual disks for each VM |

The openSUSE monitoring server was allocated approximately 2 GB of RAM,
while the remaining resources were distributed between Ubuntu and Rocky
Linux.

### 6.2. Software Requirements

The main software components were:

|                     |                                     |
|---------------------|-------------------------------------|
| **Software**        | **Purpose**                         |
| Ubuntu Server       | Primary application server          |
| openSUSE Leap       | Central monitoring server           |
| Rocky Linux         | Backup application server           |
| VirtualBox          | Virtualization                      |
| Python 3            | Applications and automated recovery |
| systemd             | Service management                  |
| OpenSSH             | Secure remote administration        |
| HAProxy             | HTTP failover and failback          |
| Prometheus          | Metrics collection                  |
| Node Exporter       | Operating system metrics            |
| Grafana             | Monitoring dashboard                |
| Linux cgroups       | CPU and memory control              |
| Firewalld / SELinux | Security management                 |

### 6.3. Virtual Machine Configuration

The infrastructure consists of three interconnected virtual machines.

|        |                      |                |                    |
|--------|----------------------|----------------|--------------------|
| **VM** | **Operating System** | **IP Address** | **Role**           |
| VM1    | Ubuntu Server        | 192.168.56.101 | Primary Server     |
| VM2    | openSUSE Leap        | 192.168.56.102 | Central Controller |
| VM3    | Rocky Linux          | 192.168.56.103 | Backup Server      |

**VM1 — Ubuntu Server** Hosts demo-app.service, the primary
failover-web.service on port 8080, and Node Exporter on port 9100.

**VM2 — openSUSE Leap** Hosts the Central Self-Healing Monitor, HAProxy
(8008), Prometheus (9090), Grafana (3000), and Node Exporter (9100).

**VM3 — Rocky Linux** Hosts rocky-demo.service, the backup
failover-web.service on port 8080, and Node Exporter (9100).

The Rocky Linux demo application also uses a 50% CPU quota and a 256 MiB
memory limit.

### 6.4. Network Configuration

Two VirtualBox network adapters were configured:

**NAT Adapter:** Provides external network connectivity.

**Host-Only Adapter:** Enables private communication between the Windows
host and the Linux servers.

The virtual machines communicate through the 192.168.56.0/24 network.

The main service ports are:

|          |               |                                    |
|----------|---------------|------------------------------------|
| **Port** | **Service**   | **Purpose**                        |
| 22       | SSH           | Remote administration and recovery |
| 8080     | HTTP          | Primary and backup applications    |
| 8008     | HAProxy       | HTTP entry point                   |
| 9090     | Prometheus    | Metrics collection                 |
| 9100     | Node Exporter | System metrics                     |
| 3000     | Grafana       | Monitoring dashboard               |

SSH key-based authentication was configured between openSUSE and the
application servers. Grafana was accessed from Windows through SSH port
forwarding.

### 6.5. System Architecture

The architecture consists of three Linux virtual machines connected
through a private network.

The openSUSE server acts as the central controller, communicating with
Ubuntu and Rocky Linux.

The system supports three main operations:

**Automatic Recovery:** The central monitor checks remote systemd
services and heartbeat files through SSH. Failed applications are
automatically restarted.

**High Availability:** HAProxy forwards HTTP traffic to Ubuntu and
redirects requests to Rocky Linux when the primary backend becomes
unavailable.

**Infrastructure Monitoring:** Prometheus collects metrics from Node
Exporter on all three servers, while Grafana visualizes CPU, RAM, disk,
network, and service information.

*Figure 1. Multi-Node Linux Self-Healing and High Availability System
Architecture.*

### 6.6. Main System Components

**Central Self-Healing Monitor** A Python application on openSUSE
detects stopped or unresponsive services and performs recovery through
SSH and systemd.

**HAProxy** Provides HTTP health checks, automatic failover to Rocky
Linux, and failback to Ubuntu after recovery.

**Prometheus and Node Exporter** Collect operating system metrics from
all three Linux servers.

**Grafana** Provides a centralized dashboard displaying resource
utilization, server availability, and HTTP service status.

**Linux Resource Management** Systemd and Linux cgroups enforce CPU and
memory restrictions on Rocky Linux.

### 6.7. System Operation Workflow

During normal operation, Ubuntu serves HTTP requests while openSUSE
monitors application health and system resources.

If a monitored application fails, the central monitor attempts automatic
recovery using SSH and systemd.

If the Ubuntu HTTP backend becomes unavailable, HAProxy redirects
traffic to Rocky Linux until Ubuntu recovers.

Meanwhile, Prometheus continuously collects system metrics, and Grafana
visualizes infrastructure performance.

**This architecture demonstrates Linux service management, automated
recovery, resource control, high availability, and centralized
monitoring in a distributed environment.**

<img src="../images/image1.png"
style="width:5.75764in;height:4.36806in" />

## 7. Implementation Process

The **Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System** was implemented through several
stages, including virtual machine deployment, Linux configuration,
networking, Python application development, centralized service
recovery, resource management, HTTP failover, infrastructure monitoring,
and system testing.

The implementation was carried out using three Linux virtual machines
running on Oracle VirtualBox.

### 7.1. Virtual Machine Installation and Configuration 

###  The first stage involved creating three independent virtual machines using Oracle VirtualBox on a Windows host computer with 16 GB of RAM. The following operating systems were installed:

|                     |                           |                            |
|---------------------|---------------------------|----------------------------|
| **Virtual Machine** | **Operating System**      | **Role**                   |
| VM1                 | Ubuntu Server 26.04.1 LTS | Primary Application Server |
| VM2                 | openSUSE Leap 16.1        | Central Monitoring Server  |
| VM3                 | Rocky Linux 10.3          | Backup Application Server  |

Each virtual machine was configured with virtual CPU, RAM, storage, and
network interfaces.The Linux operating systems were installed from their
respective ISO images.After installation, the system information was
verified using: hostnamectl — displays hostname, operating system, and
architecture information. cat /etc/os-release — displays Linux
distribution and version. uname -m — displays processor architecture.
free -h — displays memory utilization. df -h — displays storage
utilization.

> <img src="../images/image2.png"
> style="width:5.7625in;height:3.10278in"
> alt="Ekran şəkli 2026-12-02 015250" />
>
> <img src="../images/image3.png"
> style="width:5.76181in;height:3.58403in"
> alt="Ekran şəkli 2026-12-02 015306" />
>
> <img src="../images/image4.png"
> style="width:5.76736in;height:2.51181in"
> alt="Ekran şəkli 2026-12-02 015322" /><img src="../images/image5.png"
> style="width:5.75903in;height:2.55069in"
> alt="Ekran şəkli 2026-12-02 020619" /><img src="../images/image6.png"
> style="width:5.76389in;height:2.65139in"
> alt="Ekran şəkli 2026-12-02 020603" /><img src="../images/image7.png"
> style="width:5.76667in;height:3.02083in"
> alt="Ekran şəkli 2026-12-02 020523" />

All three virtual machines were successfully installed and configured.

### 7.2. Network Configuration

The next stage involved configuring network communication between the
three Linux servers.

Each virtual machine used two network adapters:**NAT Adapter:** Provided
external network connectivity.

**Host-Only Adapter:** Enabled communication between the Windows host
and the Linux virtual machines.

Static IP addresses were assigned to the Host-Only interfaces.

|               |                |
|---------------|----------------|
| **Server**    | **IP Address** |
| Ubuntu Server | 192.168.56.101 |
| openSUSE Leap | 192.168.56.102 |
| Rocky Linux   | 192.168.56.103 |

The private network was configured using the 192.168.56.0/24 subnet.

Network interfaces and IP addresses were verified using:

> ip a or ip route

Communication between the servers was tested using the following
commands from openSUSE:

> ping -c 4 192.168.56.101
>
> ping -c 4 192.168.56.103
>
> <img src="../images/image8.png"
> style="width:5.7625in;height:1.67431in" />

Successful communication confirmed that the virtual machines could
exchange network packets through the Host-Only Network.

### 7.3. SSH Installation and Remote Access

Secure Shell (SSH) was configured to enable remote administration and
communication between the Linux servers.

The SSH server was enabled on Ubuntu, openSUSE, and Rocky Linux.

Remote access was tested using: **Ubuntu Server:** ssh
ibo@192.168.56.101

**openSUSE Leap:** ssh <MONITOR@192.168.56.102> **Rocky Linux:** ssh
rocky@192.168.56.103

SSH key-based authentication was configured between the central
monitoring server and the application servers.

This allowed openSUSE to execute remote monitoring and recovery commands
without requiring interactive password entry.

For example:

ssh ibo@192.168.56.101 "systemctl is-active demo-app"

ssh rocky@192.16856.103 "systemctl is-active
rocky-demo"<img src="../images/image9.png"
style="width:5.76597in;height:0.64167in" />

Restricted sudo permissions were also configured to allow the designated
users to start and restart their specific application services. These
permissions enabled automatic recovery while avoiding unrestricted
administrative access.

### 7.4. Python Application Development on Ubuntu

A Python demonstration application was developed on Ubuntu Server.

The project directory was created under: /home/ibo/selfhealingsystem/

The application file was named: demo_app.py

The application periodically generates activity messages and updates a
heartbeat file.

**Heartbeat file location:** /home/ibo/selfhealingsystem/state/heartbeat

The application updates its heartbeat approximately every five seconds.
A systemd service was created to manage the Python application.
**Service name:** demo-app.service

The service was configured to execute the Python application and operate
independently of an interactive terminal.

The following commands were used for service management:

> sudo systemctl start demo-app
>
> sudo systemctl stop demo-app
>
> sudo systemctl restart demo-app
>
> systemctl status demo-app
>
> systemctl is-active demo-app
>
> <img src="../images/image10.png"
> style="width:5.76181in;height:2.47917in" />

Systemd provided a consistent mechanism for controlling the
application's lifecycle.

The Ubuntu application's automatic recovery was managed by the
centralized monitoring system rather than a separate active local
recovery monitor.

### 7.5. Python Application Development on Rocky Linux

A second Python demonstration application was implemented on Rocky
Linux.

The application directory was: /home/rocky/selfhealing/

The application periodically updates its heartbeat file:
/home/rocky/selfhealing/heartbeat

The application was registered as a systemd service named:
rocky-demo.service

Service management commands included:

> sudo systemctl start rocky-demo
>
> sudo systemctl stop rocky-demo
>
> sudo systemctl restart rocky-demo
>
> systemctl status rocky-demo
>
> systemctl is-active rocky-demo
>
> <img src="../images/image11.png"
> style="width:5.75694in;height:1.89792in" />

This application was used to demonstrate automatic service recovery,
heartbeat-based failure detection, CPU throttling, and memory resource
management.

### 7.6. Central Self-Healing Monitoring System 

### The central monitoring application was developed in Python and deployed on openSUSE.

**Project directory:** /home/MONITOR/central-monitor/

**Python script:** central_monitor.py

<img src="../images/image12.png"
style="width:5.76042in;height:1.06528in" />

The monitoring program communicates with Ubuntu and Rocky Linux using
SSH. It periodically checks the state of the following services: Ubuntu:
demo-app.service Rocky Linux: rocky-demo.service

The monitoring interval was configured to approximately five seconds.
The monitoring application evaluates two main conditions:

**1. Service Status** The monitor remotely executes systemctl is-active
to determine whether the application service is running.

If the service is inactive, the monitor attempts to start it through
SSH.

**2. Heartbeat Status**

The monitor checks the modification time of the application's heartbeat
file.

A heartbeat that has not been updated within the configured threshold of
approximately 20 seconds is considered stale.

If the service remains active but its heartbeat is stale, the monitor
attempts to restart the application.

The monitoring program was registered as:

central-self-healing.service

The service was configured to start automatically when openSUSE boots.

The following commands were used to manage and inspect it:

> systemctl status central-self-healing
>
> systemctl is-active central-self-healing
>
> sudo journalctl -u central-self-healing -f
>
> sudo journalctl -u central-self-healing -n 30 --no-pager
>
> <img src="../images/image13.png"
> style="width:5.75972in;height:1.32986in" />
>
> <img src="../images/image14.png"
> style="width:5.76319in;height:2.12569in" />

The monitoring system also implements error handling for SSH
communication failures and limits recovery attempts to three consecutive
attempts.This prevents unlimited restart attempts when recovery
repeatedly fails.

### 7.7. Heartbeat-Based Application Freeze Detection

A heartbeat mechanism was introduced to detect applications that remain
active at the operating system level but stop making progress.The
application regularly updates a heartbeat file, allowing the central
monitor to verify that useful work is continuing.This mechanism was
tested on Rocky Linux by suspending the application's main
process.First, the process ID was retrieved:

systemctl show rocky-demo -p MainPID

The application process was then suspended using the SIGSTOP signal.

The signal prevents the process from executing without immediately
terminating it.

Although systemd initially continued to report the service as active,
the application stopped updating its heartbeat file.

The central monitor detected the stale heartbeat and initiated recovery
by restarting the service.

This test demonstrated the difference between **process existence** and
**application health**.

### 7.8. CPU and Memory Resource Management

Linux control groups (cgroups) were used to restrict resource
consumption on Rocky Linux.

The following systemd resource settings were configured for
rocky-demo.service:

|             |           |                          |
|-------------|-----------|--------------------------|
| **Setting** | **Value** | **Purpose**              |
| CPUQuota    | 50%       | Limit CPU execution time |
| MemoryMax   | 256M      | Limit memory consumption |

The configuration was verified using:

systemctl show rocky-demo -p CPUQuotaPerSecUSec -p MemoryMax

The resulting properties included:

> CPUQuotaPerSecUSec=500ms MemoryMax=268435456
>
> <img src="../images/image15.png"
> style="width:5.76389in;height:0.87778in" />

**CPU Throttling Test**

A separate CPU-intensive Python workload was executed inside a systemd
scope configured with a 50% CPU quota.

The measured CPU execution time was approximately 3.96 seconds during
eight seconds of elapsed time.

The resulting CPU usage ratio was:

**CPU Usage = 6,38/18,23=35%**

This confirmed that the resource restriction was being enforced in the
test environment.

**Memory OOM Test**

<img src="../images/image16.png"
style="width:5.76319in;height:1.24653in" /><img src="../images/image17.png"
style="width:5.76806in;height:1.80764in" />

A separate memory-limited systemd scope was configured with:

> MemoryMax=256M MemorySwapMax=0

A Python process attempted to allocate approximately 300 MiB of memory.

The Linux kernel detected the memory cgroup limit violation and
terminated the test process.

The resulting kernel messages were inspected using:

sudo journalctl -k --no-pager

The logs included an Out-of-Memory event reporting that the Python
process was killed.

These tests demonstrated CPU scheduling restrictions and memory
allocation control using Linux cgroups.

### 7.9. HTTP Application Deployment

Two Python-based HTTP applications were deployed to demonstrate service
availability and automatic failover.

**Ubuntu Server — Primary HTTP Backend**

Application directory:

/home/ibo/failover-web/

Application script:

app.py <img src="../images/image18.png"
style="width:5.175in;height:0.84653in" />

**Rocky Linux — Backup HTTP Backend**

A corresponding backup HTTP application was configured on Rocky Linux.

Both applications were managed by systemd using the service name:

failover-web.service

Both HTTP applications listen on TCP port 8080 and expose a health-check
endpoint:

/health

The endpoint returns a JSON response identifying the responding server.

Example Ubuntu response:

{"status":"healthy","server":"Ubuntu","service":"Failover Demo"}

Example Rocky Linux response:

{"status":"healthy","server":"Rocky Linux","service":"Failover Demo"}

<img src="../images/image19.png"
style="width:5.76806in;height:0.425in" />

The services were configured to start automatically during system
startup.

Their status was verified using:

> systemctl is-active failover-web
>
> systemctl status failover-web

These applications formed the backend infrastructure for HAProxy.

<img src="../images/image20.png"
style="width:5.75903in;height:1.62639in" />

### 7.10. HAProxy Installation and Configuration

HAProxy was installed on the openSUSE monitoring server to provide
automatic HTTP failover.

The main configuration file was:

/etc/haproxy/haproxy.cfg

<img src="../images/image21.png"
style="width:5.75972in;height:0.66667in" />

HAProxy was configured to listen on:

192.168.56.102:8008

The backend servers were configured as follows:

|             |                     |          |
|-------------|---------------------|----------|
| **Backend** | **Address**         | **Role** |
| Ubuntu      | 192.168.56.101:8080 | Primary  |
| Rocky Linux | 192.168.56.103:8080 | Backup   |

HTTP health checks were configured to use the /health endpoint.

The Rocky Linux backend was designated as the backup server.

During normal operation, requests are forwarded to Ubuntu.

When Ubuntu's HTTP backend becomes unavailable, HAProxy automatically
selects Rocky Linux.

After Ubuntu becomes healthy again, HAProxy returns traffic to the
primary backend.

The HAProxy service was managed using:

> systemctl status haproxy
>
> systemctl is-active haproxy
>
> sudo systemctl restart haproxy
>
> <img src="../images/image22.png"
> style="width:5.76736in;height:2.87361in" />

The client-facing endpoint was tested using:

curl
http://192.168.56.102:8008/health<img src="../images/image23.png"
style="width:5.76389in;height:0.34722in" />

During implementation, an SELinux restriction prevented HAProxy from
binding to the initially selected TCP port 8081.

The service was subsequently configured to use TCP port 8008, which was
compatible with the existing security policy.

Automatic failover and failback were successfully verified.

### 7.11. Prometheus and Node Exporter Installation

Prometheus was installed on openSUSE to collect infrastructure
performance metrics.

Prometheus Node Exporter was installed on all three Linux servers. Node
Exporter exposes operating system metrics such as:

CPU utilization Available and total memory Filesystem capacity Network
traffic Systemd service states

The exporters were configured to expose metrics on TCP port 9100.

The Ubuntu exporter was managed using: prometheus-node-exporter

The Rocky Linux exporter was also managed using:
prometheus-node-exporter

The openSUSE exporter used: prometheus-node_exporter

<img src="../images/image24.png"
style="width:5.75764in;height:1.0875in" />

The Prometheus server was configured to collect metrics from:

openSUSE — 127.0.0.1:9100 Ubuntu — 192.168.56.101:9100 Rocky Linux —
192.168.56.103:9100

The main Prometheus configuration file was:

/etc/prometheus/prometheus.yml

Separate scrape jobs were configured for:

> opensuse-node ubuntu-node rocky-node

Prometheus uses a **pull-based monitoring model**, periodically
requesting metrics from Node Exporter.

The configuration was validated using:

sudo promtool check config /etc/prometheus/prometheus.yml

The Prometheus service was verified using:

systemctl is-active prometheus

The Prometheus targets were checked, and all three Node Exporter
endpoints were confirmed to be healthy.

### 7.12. Grafana Installation and Dashboard Configuration

Grafana was installed on the openSUSE server to visualize the collected
infrastructure metrics.

The Grafana service was managed through:

grafana-server.service

Its operating status was verified using:

systemctl is-active grafana-server

Grafana listens on TCP port 3000.

To access Grafana securely from the Windows host, SSH local port
forwarding was configured using:

ssh -N -L 3000:127.0.0.1:3000 MONITOR@192.168.56.102

The Grafana dashboard was then accessed through:

http://127.0.0.1:3000<img src="../images/image25.png"
style="width:5.76181in;height:3.09792in" />

Prometheus was configured as the Grafana data source using:

http://127.0.0.1:9090

A dashboard named **Multi-Node Linux Infrastructure Monitoring** was
created.

The main dashboard panels included:

> CPU Usage (%) RAM Usage (%) Disk Usage (%) Network Traffic (RX/TX)
> Server Availability (UP/DOWN)

Additional application-level monitoring was configured using Node
Exporter's systemd metrics.

The node_systemd_unit_state metric was used to monitor the state of the
HTTP services running on Ubuntu and Rocky Linux.

The **HTTP Failover — Service Status** panel displayed the primary and
backup HTTP service states.

During a controlled failover test, the Ubuntu HTTP service was shown as
DOWN while the Rocky Linux backup service remained UP.

A corresponding Prometheus query was also prepared for monitoring
demo-app.service on Ubuntu.

These service metrics indicate systemd service states. HAProxy backend
selection was verified separately through HTTP requests to the /health
endpoint.

### 7.13. Firewall and Security Configuration

Security measures were implemented to protect communication between the
Linux servers.

**SSH Authentication**

SSH key-based authentication was configured for remote monitoring and
administration.

**Restricted sudo Permissions**

Specific users were permitted to execute only the service-management
commands required for automated recovery.

**Firewall Configuration**

Network access rules were configured to allow necessary service traffic.

On Rocky Linux, a firewall rich rule was created to permit Node Exporter
access from the openSUSE monitoring server.

The monitoring source address was restricted to:

192.168.56.102/32

The permitted destination port was:

9100/tcp

**SELinux Enforcement**

SELinux remained enabled on the openSUSE monitoring server.

The HAProxy port configuration was adjusted to comply with the existing
security policy.

**Grafana Access**

Grafana was accessed through SSH tunneling, and the initial
administrator password was changed.

These measures reduced unnecessary network exposure while allowing the
system to function.

### 7.14. System Integration and Functional Testing

After configuring all components, the three-node infrastructure was
tested as an integrated system.

The following practical tests were performed:

|                            |                                             |
|----------------------------|---------------------------------------------|
| **Test**                   | **Objective**                               |
| SSH Connectivity           | Verify communication between Linux servers  |
| Service Verification       | Confirm systemd services are operational    |
| Automatic Self-Healing     | Recover stopped applications                |
| HAProxy Failover/Failback  | Maintain HTTP service availability          |
| HTTP Benchmark             | Measure request performance and throughput  |
| CPU Throttling             | Verify CPU quota enforcement                |
| Prometheus and Grafana     | Monitor infrastructure and service states   |
| Heartbeat Freeze Detection | Recover unresponsive applications           |
| OOM Killer Test            | Verify memory limit enforcement             |
| Recovery Time Measurement  | Measure service restoration time            |
| SSH Failure Detection      | Evaluate the limitations of remote recovery |

The tests confirmed that the system could automatically recover
monitored applications, redirect HTTP traffic to a backup server,
enforce resource limits, and provide centralized monitoring.

Performance measurements and detailed test results are presented in
**Section 9: Testing and Results**.

### 7.15. Final System Verification

The final implementation stage involved verifying the operational status
of the major infrastructure components.

On openSUSE, the following services were checked:

> central-self-healing Haproxy Prometheus grafana-server
> prometheus-node_exporter

On Ubuntu, the following services were checked:

> demo-app failover-web prometheus-node-exporter

On Rocky Linux, the following services were checked:

> rocky-demo failover-web prometheus-node-exporter

All required services were confirmed to be active during the final
verification. The HAProxy HTTP endpoint was also tested to verify that
Ubuntu was serving as the primary backend under normal conditions.

**Implementation Summary** The completed infrastructure integrates three
Linux operating systems, centralized Python-based self-healing,
heartbeat monitoring, systemd service management, CPU and memory
resource control, SSH remote administration, HAProxy failover,
Prometheus metrics collection, and Grafana visualization.

The implementation demonstrates how Linux operating system features can
be combined to develop a functional, distributed, partially
fault-tolerant server infrastructure.

|                                       |
|---------------------------------------|
| 8\. Processes and Resource Management |

Process and resource management are fundamental responsibilities of an
operating system. Linux manages the execution of processes and threads,
allocates CPU time, controls memory consumption, and provides mechanisms
for monitoring and controlling system resources.

In the **Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System**, process and resource management were
demonstrated using systemd, Python applications, Linux control groups
(cgroups), process signals, and monitoring tools.

Practical experiments were performed to investigate automatic process
recovery, CPU throttling, memory limits, Out-of-Memory (OOM) handling,
and application freeze detection.

### 8.1. Linux Process Management

A process is an instance of a running program. Each process has a unique
Process ID (PID), allocated memory, execution state, and access to
operating system resources.

The project uses multiple Linux processes distributed across three
virtual machines.

|                      |                              |                                            |
|----------------------|------------------------------|--------------------------------------------|
| **Operating System** | **Process / Service**        | **Responsibility**                         |
| Ubuntu Server        | demo-app.service             | Primary monitored Python application       |
| Ubuntu Server        | failover-web.service         | Primary HTTP application                   |
| Rocky Linux          | rocky-demo.service           | Secondary monitored Python application     |
| Rocky Linux          | failover-web.service         | Backup HTTP application                    |
| openSUSE             | central-self-healing.service | Centralized failure detection and recovery |
| openSUSE             | haproxy.service              | HTTP traffic management and failover       |
| openSUSE             | prometheus.service           | Infrastructure metrics collection          |
| openSUSE             | grafana-server.service       | Monitoring visualization                   |
| All three servers    | Node Exporter                | Operating system metrics collection        |

The Linux kernel manages these processes and allocates system resources
to them.

The following commands were used to investigate running processes:

ps aux

top

The ps aux command displays active processes, their owners, process IDs,
CPU usage, and memory consumption.

The top command provides an interactive view of running processes and
their resource utilization.

These commands helped verify process execution and analyze system
activity.

### 8.2. Systemd Service Management

Systemd is the service manager used by all three Linux distributions in
the project.

It manages the lifecycle of applications and services, including
startup, shutdown, execution status, and service supervision.

Python applications were configured as systemd services so they could
run independently of interactive terminals.

For example, the Ubuntu demo application was managed using:

systemctl status demo-app

systemctl is-active demo-app

The following commands were used to control the application:

sudo systemctl start demo-app

sudo systemctl stop demo-app

sudo systemctl restart demo-app

The same approach was used for rocky-demo.service, failover-web.service,
and the central monitoring components.

Systemd also allows administrators to inspect service properties,
identify the main process, and apply resource restrictions.

For example:

systemctl show rocky-demo -p MainPID

This command displays the main process ID associated with the Rocky
Linux demo service.

Systemd was essential for the project's automatic recovery mechanism
because the central monitoring application uses systemd status
information to detect and recover failed services.

### 8.3. Process States and Signals

Linux processes can exist in different execution states, including
running, sleeping, stopped, and terminated.

The project demonstrated process state control using Linux signals.

The SIGSTOP signal was used to suspend the Rocky Linux demo application
without terminating its process.

First, the process ID was retrieved:

pid=\$(systemctl show -p MainPID --value rocky-demo)

echo "\$pid"

The process was then suspended using:

sudo kill -STOP "\$pid"

After receiving SIGSTOP, the process could no longer execute
instructions or update its heartbeat file.

However, its systemd service initially remained in the active state.

The central monitoring system detected that the heartbeat had become
stale and attempted to restart the service.

The service status was verified using:

systemctl is-active rocky-demo

This experiment demonstrated that a process can remain present in the
operating system while becoming unresponsive.

It also illustrated the importance of application-level health
monitoring rather than relying exclusively on process existence.

### 8.4. Threads and Concurrent Execution

A thread is an execution unit within a process. Multiple threads can
share the same process memory while performing different tasks.

Linux schedules individual runnable tasks, including threads, on
available CPU resources.

In this project, concurrent execution was demonstrated during HTTP
performance testing.

A Python benchmark program used ThreadPoolExecutor to execute multiple
HTTP requests concurrently.

The following configuration was used:

python3 - \<\<'PY'

import time

import urllib.request

from concurrent.futures import ThreadPoolExecutor

URL = "http://192.168.56.102:8008/health"

def send_request(i):

try:

with urllib.request.urlopen(URL, timeout=5) as response:

return response.status == 200

except Exception:

return False

start = time.perf_counter()

with ThreadPoolExecutor(max_workers=10) as pool:

results = list(pool.map(send_request, range(100)))

duration = time.perf_counter() - start

successful = sum(results)

print("Total Requests:", 100)

print("Successful:", successful)

print("Failed:", 100 - successful)

print("Duration:", round(duration, 2), "seconds")

print("Throughput:", round(100 / duration, 2), "req/s")

PY

<img src="../images/image26.png"
style="width:5.76181in;height:2.38681in" />

### 8.5. CPU Scheduling and Resource Allocation

CPU scheduling determines which runnable tasks receive CPU execution
time.

Linux uses kernel scheduling mechanisms to share CPU resources among
processes and threads.

In a system running multiple services, the scheduler must allocate
processing time among Python applications, HTTP servers, monitoring
agents, and other operating system tasks.

However, a CPU-intensive process may attempt to consume most of the
available CPU capacity.

To demonstrate resource management, the Rocky Linux application was
configured using Linux control groups.

The following systemd configuration was applied:

\[Service\] CPUQuota=50% MemoryMax=256M

The CPUQuota=50% setting limits the service's total CPU execution time
to the equivalent of 50% of one logical CPU.This quota applies to the
service's cgroup rather than directly limiting the processing speed of
an individual CPU core.When the process group exhausts its allocated CPU
quota during a quota period, the Linux kernel temporarily restricts
further CPU execution until the quota is replenished. This mechanism is
known as **CPU throttling**.CPU throttling does not normally terminate
the process. Instead, it limits the CPU time available to the process
group.

### 8.6. CPU Throttling Experiment

A practical CPU throttling experiment was performed on Rocky Linux.

The configured service limit was verified using:

systemctl show rocky-demo -p CPUQuotaPerSecUSec

The resulting value was:

CPUQuotaPerSecUSec=500ms

This represents a CPU quota equivalent to half of one CPU-second per
second.

A separate CPU-intensive Python workload was executed using systemd-run
with a 50% CPU quota.

The measured results were:**CPU Usage = 6,38/18,23=35%**

### 8.7. Memory Allocation and Resource Management

Memory management is another fundamental function of the Linux operating
system.

The operating system allocates memory to processes and manages virtual
memory, physical memory, and memory reclamation.

Without resource restrictions, a process may consume substantial amounts
of RAM, potentially affecting other applications.

The project demonstrated memory control using the MemoryMax property
provided by systemd.

The Rocky Linux demo service was configured with:

MemoryMax=256M

The effective memory limit was verified using:

systemctl show rocky-demo -p MemoryMax

The resulting value was:

MemoryMax=268435456

This value represents 268,435,456 bytes, equivalent to **256 MiB**.

Linux enforces this restriction through memory control groups.

Memory usage within the cgroup is monitored by the kernel, which
attempts memory reclamation when the limit is approached.

If the memory demand cannot be satisfied within the configured limit, an
Out-of-Memory condition may occur.

### 8.8. Out-of-Memory (OOM) Killer Experiment

An Out-of-Memory experiment was performed on Rocky Linux to demonstrate
memory limit enforcement.

A separate Python test process was executed inside a systemd scope
configured with:

MemoryMax=256M

MemorySwapMax=0

The test process attempted to allocate approximately 300 MiB of memory.

Because the process required more memory than the configured cgroup
limit permitted, the Linux kernel triggered an OOM event.

Kernel messages were examined using:

sudo journalctl -k --no-pager

The logs included messages similar to:

Memory cgroup out of memory

Killed process ... (python3)

**Observed Results**

|                               |                         |
|-------------------------------|-------------------------|
| **Parameter**                 | **Value**               |
| Memory limit                  | 256 MiB                 |
| Requested memory allocation   | 300 MiB                 |
| Swap allowance for test scope | 0                       |
| Kernel response               | OOM condition           |
| Process result                | Test process terminated |

**Result:** The Linux kernel enforced the memory restriction and
terminated the memory-intensive test process.

Importantly, this was a cgroup-specific OOM event. It did not mean that
all available physical RAM on the Rocky Linux virtual machine had been
exhausted.

The experiment was performed in a separate test scope to avoid
intentionally exhausting the production demo application's memory.

### 8.9. Automatic Process Recovery and Heartbeat Management

The central monitoring system was implemented to detect and recover
stopped or unresponsive application processes.

It runs on openSUSE as:

central-self-healing.service

The monitor communicates with Ubuntu and Rocky Linux through SSH.

It periodically checks the operating state of:

> demo-app.service on Ubuntu. rocky-demo.service on Rocky Linux.

The monitor uses two detection mechanisms.

**Service Status Monitoring**

The central monitor executes remote systemctl is-active commands.

If a monitored service is inactive, the monitor attempts to start it.

**Heartbeat Monitoring**

Each monitored Python application updates a heartbeat file approximately
every five seconds.

The monitor checks the modification time of these files.

If a heartbeat becomes stale beyond the configured threshold of
approximately 20 seconds, the monitor attempts to restart the
application.

The implementation also limits repeated recovery attempts to a maximum
of three attempts.

Recovery events are recorded through systemd journal logging.

The monitoring logs can be inspected using:

sudo journalctl -u central-self-healing -f

Previous recovery experiments measured the following service restoration
times:

|               |                   |
|---------------|-------------------|
| **Server**    | **Recovery Time** |
| Rocky Linux   | 3.407 seconds     |
| Ubuntu Server | 7.110 seconds     |

These measurements represent individual service recovery tests and may
vary depending on the monitoring interval, SSH execution, and service
startup timing.

The experiment demonstrated coordination between operating system
service management and application-level monitoring.

### 8.10. Resource Monitoring with Prometheus and Grafana

The project also implemented centralized monitoring of operating system
resources.

Prometheus Node Exporter was installed on Ubuntu, openSUSE, and Rocky
Linux.

Prometheus collects metrics from these exporters, while Grafana
visualizes the collected data.

The monitoring dashboard includes:

|                     |                                                      |
|---------------------|------------------------------------------------------|
| **Metric**          | **Purpose**                                          |
| CPU Usage (%)       | Monitor processor utilization                        |
| RAM Usage (%)       | Monitor memory consumption                           |
| Disk Usage (%)      | Monitor filesystem capacity                          |
| Network Traffic     | Monitor incoming and outgoing network traffic        |
| Server Availability | Verify Node Exporter scrape availability             |
| HTTP Service Status | Monitor the primary and backup HTTP systemd services |

Application service status was monitored using the Prometheus metric:

node_systemd_unit_state

For example, the following PromQL query monitors the Ubuntu demo
application's active state:

node_systemd_unit_state{

job="ubuntu-node",

name="demo-app.service",

state="active"

}

A result of 1 indicates that the service is active, while 0 indicates
that it is not in the active state.The HTTP service monitoring panel
uses the same metric to monitor failover-web.service on Ubuntu and Rocky
Linux.During a controlled failover test, the Grafana dashboard showed
the Ubuntu HTTP service as DOWN while the Rocky Linux backup service
remained UP.

This demonstrated how operating system service states can be monitored
centrally.

Actual HTTP backend selection was independently verified through HAProxy
health-check requests.

### 8.11. Summary of Resource Management Experiments

The project demonstrated several important operating system mechanisms
through practical experiments.

|                                |                                      |                                          |
|--------------------------------|--------------------------------------|------------------------------------------|
| **Experiment**                 | **Linux Mechanism**                  | **Observed Result**                      |
| Application service management | systemd                              | Services successfully controlled         |
| Automatic recovery             | systemd + SSH + Python               | Failed services restored                 |
| Application freeze detection   | Linux signals + heartbeat            | Frozen application recovered             |
| Concurrent HTTP benchmark      | Python threads + OS scheduling       | 100 successful requests                  |
| CPU throttling                 | CPU cgroups                          | 49.5% measured CPU ratio                 |
| Memory restriction             | Memory cgroups                       | 256 MiB limit enforced                   |
| OOM handling                   | Linux OOM Killer                     | Memory-intensive test process terminated |
| Resource monitoring            | Node Exporter + Prometheus + Grafana | Three Linux nodes monitored              |

### 8.12. Conclusion

The implementation successfully demonstrated core Linux process and
resource management concepts through practical experimentation.Systemd
was used to manage services and inspect process execution states. Linux
signals demonstrated how applications can be suspended without being
terminated. Python threads were used to generate concurrent HTTP
workloads.Linux control groups were used to restrict CPU and memory
usage, and practical tests demonstrated CPU throttling and OOM
handling.The centralized self-healing monitor showed how process and
service management could be integrated with automated failure detection
and recovery.Finally, Prometheus and Grafana provided visibility into
operating system resource utilization and service states.

### 9 Overall Testing Summary

The experiments also identified several limitations, including
dependence on SSH connectivity, the presence of a centralized management
node, and performance variability caused by networking and virtual
machine conditions.

The following table summarizes the eleven practical tests performed
during the project.

|          |                                          |                       |
|----------|------------------------------------------|-----------------------|
| **Test** | **Test Case**                            | **Result**            |
| 1        | SSH Connectivity and Linux Information   | PASS                  |
| 2        | Systemd Services and Resource Monitoring | PASS                  |
| 3        | Automatic Self-Healing                   | PASS                  |
| 4        | HTTP Failover and Failback               | PASS                  |
| 5        | HTTP Performance Benchmark               | PASS                  |
| 6        | CPU Throttling                           | PASS                  |
| 7        | Prometheus and Grafana Monitoring        | PASS                  |
| 8        | Heartbeat Freeze Detection               | PASS                  |
| 9        | OOM Killer and Memory Restrictions       | PASS                  |
| 10       | Recovery Time Measurement                | PASS                  |
| 11       | SSH Failure Detection                    | PASS — Detection only |

The test results confirm that the implemented system performs its main
functions successfully within the tested virtualized environment.

## 10. Advantages

The **Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System** provides several advantages in
reliability, automation, performance, resource management, flexibility,
cost efficiency, and security.By combining three Linux distributions
with systemd, Python, HAProxy, Prometheus, and Grafana, the project
demonstrates how operating system technologies can be integrated to
create a more reliable and manageable server infrastructure.

### 10.1. Automatic Failure Detection and Recovery

One of the main advantages of the proposed system is its ability to
automatically detect and recover application failures.The centralized
Python monitoring service running on openSUSE periodically checks the
application services on Ubuntu and Rocky Linux.When a monitored
application stops, the central monitor detects the failure and attempts
to restart the service through SSH and systemd.The system also uses
heartbeat monitoring to identify applications that remain active but are
no longer making progress.This reduces the need for manual
administrative intervention and helps restore application functionality
after failures.During practical testing, the system successfully
recovered stopped and frozen applications. The measured recovery times
were;<img src="../images/image27.png"
style="width:5.76319in;height:2.76042in" /><img src="../images/image28.png"
style="width:5.76528in;height:2.21597in" />

### 10.2. Improved Service Reliability and High Availability

The system uses HAProxy to improve HTTP service availability. Ubuntu
operates as the primary server, while Rocky Linux serves as the
backup.If Ubuntu becomes unavailable, HAProxy automatically redirects
requests to Rocky Linux and restores traffic to Ubuntu after
recovery.This functionality was successfully demonstrated during
failover and failback testing. However, the central openSUSE server
remains a single point of failure.

### 10.3. Centralized Infrastructure Monitoring

Prometheus, Node Exporter, and Grafana provide centralized monitoring of
all three Linux servers.The dashboard displays CPU, RAM, disk usage,
network traffic, server availability, and HTTP service status.During
testing, Grafana successfully displayed Ubuntu as DOWN and Rocky Linux
as UP when the primary HTTP service was stopped.This improves system
visibility and simplifies troubleshooting.

### 10.4. Efficient CPU and Memory Resource Management: Linux cgroups were used to control CPU and memory consumption on Rocky Linux.

The following restrictions were configured: CPUQuota=50% MemoryMax=256M
The CPU throttling test measured **49.5% CPU usage**, confirming
effective CPU restriction.

A separate memory test demonstrated that Linux terminated a process
exceeding the configured memory limit.These mechanisms improve resource
isolation and help prevent excessive resource consumption.

### 10.5. Improved Administrative Efficiency and Usability

The system uses standard Linux administration tools, including systemd,
SSH, and journalctl.The centralized monitoring server can check and
recover applications remotely, reducing manual administration.Grafana
also provides a graphical interface for monitoring infrastructure
performance and identifying service problems.

### 10.6. Cross-Distribution Compatibility and Flexibility

The project uses Ubuntu Server, openSUSE Leap, and Rocky Linux to
demonstrate compatibility between different Linux environments.Common
technologies such as systemd, Python, SSH, and Node Exporter operate
across all three distributions.The modular architecture also allows
applications and monitoring components to be managed independently.

### 10.7. Cost Efficiency

The project was implemented using Oracle VirtualBox and primarily
open-source software.All three Linux virtual machines run on a single
Windows computer, eliminating the need for separate physical servers
during laboratory testing.This reduces infrastructure and software
licensing costs, making the system suitable for educational and
experimental environments.

### 10.8. Modularity and Potential Scalability

The system separates application hosting, monitoring, recovery, and HTTP
traffic management into different components.Additional Linux servers
could be introduced by updating the monitoring, Prometheus, HAProxy, and
network configurations. However, automatic scaling was not implemented,
so scalability remains a potential improvement.

### 10.9. Security and Controlled Remote Administration

The infrastructure includes several security measures: SSH key-based
authentication.Restricted sudo permissions.Firewall access rules.SELinux
enforcement on openSUSE.SSH tunneling for Grafana access.

These measures improve access control and reduce unnecessary network
exposure.

Additional security hardening would be necessary for production
deployment.

### 10.10. Educational and Practical Advantages

The project demonstrates important Operating Systems concepts, including
process management, CPU scheduling, memory allocation, Linux cgroups,
systemd services, networking, security, and fault tolerance. Practical
tests provided valuable experience in Linux administration,
troubleshooting, automated recovery, and infrastructure monitoring.

## 11. Disadvantages and Limitations

Although the Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System successfully demonstrates automated
recovery, HTTP failover, and centralized monitoring, it has several
technical and operational limitations.

### 11.1. Single Point of Failure

The central openSUSE server hosts the Self-Healing Monitor, HAProxy,
Prometheus, and Grafana.

If this server fails, automated recovery, centralized monitoring, and
access through HAProxy become unavailable.

**Possible Improvement:** Deploy redundant monitoring and HAProxy
servers.

### 11.2. Dependency on SSH Communication

The self-healing mechanism uses SSH to monitor and restart remote
applications.

During testing, stopping SSH on Rocky Linux prevented the monitor from
performing recovery operations. SSH had to be restored manually through
the VirtualBox console.

**Possible Improvement:** Implement an independent local watchdog or
alternative management channel.

### 11.3. Polling-Based Failure Detection Delay

The central monitor checks applications approximately every five
seconds, while heartbeat failures are detected using a threshold of
approximately 20 seconds. Therefore, failure detection is not
instantaneous.

Measured service recovery times were **3.407 seconds for Rocky Linux**
and **7.110 seconds for Ubuntu**, although actual times may vary.

**Possible Improvement:** Optimize monitoring intervals or introduce
event-driven monitoring.

### 11.4. Limited Failure Recovery Coverage

The system can recover stopped or unresponsive applications, but it
cannot automatically resolve every infrastructure failure. Examples
include complete operating system crashes, virtual machine shutdowns,
hardware failures, and SSH communication failures.

**Possible Improvement:** Introduce local watchdogs and
infrastructure-level recovery mechanisms.

### 11.5. Configuration Complexity

The project uses three Linux distributions with different package
managers:

|                      |                     |
|----------------------|---------------------|
| **Operating System** | **Package Manager** |
| Ubuntu Server        | APT                 |
| openSUSE Leap        | Zypper              |
| Rocky Linux          | DNF                 |

Differences in service configurations, firewall settings, and security
policies increase administration complexity. During implementation,
HAProxy encountered SELinux restrictions, while Prometheus experienced a
YAML configuration error.

**Possible Improvement:** Use standardized configurations and
configuration management tools.

### 11.6. Hardware and Virtualization Requirements

Running three Linux virtual machines on a Windows computer with 16 GB
RAM requires significant CPU, memory, and storage resources.The central
openSUSE server also runs several monitoring services, increasing
resource consumption.Virtualization overhead may affect system
performance.

**Possible Improvement:** Allocate additional hardware resources or
distribute services across separate hosts.

### 11.7. Maintenance and Operational Overhead

The infrastructure requires regular maintenance of Linux packages,
Python applications, systemd services, SSH keys, firewall rules,
HAProxy, Prometheus, and Grafana. Changes to network addresses or
service configurations may require updates across multiple machines.

**Possible Improvement:** Implement configuration backups, automated
maintenance, and centralized log management.

### 11.8. Security Risks

Although SSH authentication, restricted sudo permissions, firewall
rules, and SELinux were configured, security risks remain. Compromised
SSH keys could allow unauthorized service operations, while unencrypted
HTTP traffic and exposed monitoring endpoints could reveal sensitive
information. **Possible Improvement:** Implement HTTPS/TLS, stronger
authentication, auditing, and improved SSH key management.

### 11.9. Performance Limitations

The system was tested using relatively small HTTP workloads in a
virtualized environment.During the initial parallel benchmark, **90 of
100 requests succeeded**, while 10 failed because of
connectivity-related timeouts. After network connectivity was restored,
a repeated test achieved **100 successful requests**. However, these
results do not demonstrate performance under large-scale production
workloads. **Possible Improvement:** Perform longer benchmarks with
higher concurrency and additional workloads.

### 11.10. Monitoring Limitations

Prometheus and Grafana provide system metrics, but service availability
indicators have limitations.The Prometheus up metric confirms whether a
monitoring target can be scraped, not whether every application is
healthy.Similarly, systemd may report an application as active even when
it is unresponsive.Short failures may also occur between monitoring
intervals.

**Possible Improvement:** Add direct HTTP monitoring and
application-specific health metrics.

### 11.11. Limited Scalability and Automation

The infrastructure consists of three manually configured virtual
machines.

Adding another server requires updates to the monitoring configuration,
HAProxy backend settings, and network security rules.

Automatic provisioning and dynamic scaling were not implemented.

**Possible Improvement:** Introduce infrastructure automation and
service discovery tools.

### 11.12. Summary of Limitations

|                           |                                  |
|---------------------------|----------------------------------|
| **Limitation**            | **Possible Improvement**         |
| Single Point of Failure   | Redundant management nodes       |
| SSH Dependency            | Local watchdog                   |
| Monitoring Delay          | Optimized monitoring intervals   |
| Limited Recovery Coverage | Additional recovery mechanisms   |
| Configuration Complexity  | Configuration management         |
| Hardware Requirements     | Increased resource capacity      |
| Maintenance Overhead      | Automated maintenance            |
| Security Risks            | TLS and improved access controls |
| Performance Limitations   | Extended load testing            |
| Monitoring Limitations    | Application-level health checks  |
| Limited Scalability       | Automated provisioning           |

### 11.13. Conclusion

The system successfully demonstrates automated recovery, high
availability, resource management, and centralized monitoring.However,
important limitations remain, particularly dependence on the openSUSE
server and SSH communication.Configuration complexity, hardware
requirements, security risks, and limited scalability must also be
considered.

**Overall, the project is a functional educational prototype that
demonstrates Linux infrastructure management while identifying areas for
future improvement.**

## 12. Problems Encountered and Solutions

During the implementation of the Multi-Node Linux Self-Healing, High
Availability and Infrastructure Monitoring System, several technical
challenges were encountered. Two of the main problems and their
solutions are described below.

### 12.1. HAProxy Port Binding Problem (SELinux)

**Problem:**

During HAProxy configuration on openSUSE, the service failed to bind to
TCP port 8081 because of SELinux security restrictions.

**Diagnosis:**

The SELinux configuration was investigated using the following commands:

getenforce

sudo semanage port -l

The results showed that SELinux was operating in Enforcing mode and that
port 8081 was associated with a security context that prevented HAProxy
from using it.

**Solution:** Instead of disabling SELinux, the HAProxy listening port
was changed from 8081 to 8008, which was permitted by the existing
security policy.

The HAProxy configuration file was updated:

/etc/haproxy/haproxy.cfg

The service was then restarted and verified using:

sudo systemctl restart haproxy

systemctl is-active haproxy

**Result:**

HAProxy started successfully on port 8008, and HTTP failover and
failback were tested successfully.

### 12.2. Prometheus YAML Configuration Error

**Problem:**During Prometheus configuration on openSUSE, a YAML
configuration error occurred because the static_configs field was
defined more than once in the same scrape configuration.This prevented
Prometheus from correctly processing its configuration.

**Diagnosis:**

The configuration file was examined:

/etc/prometheus/prometheus.yml

The following command was used to validate the configuration:

sudo promtool check config /etc/prometheus/prometheus.yml

The validation output identified the duplicate static_configs
definition.

**Solution:**

The YAML configuration was corrected by organizing the scrape jobs
properly and removing the duplicated field.After correcting the
configuration, it was validated again and Prometheus was restarted.

sudo promtool check config /etc/prometheus/prometheus.yml

sudo systemctl restart prometheus

**Result:**

Prometheus started successfully and collected metrics from all three
Linux servers: Ubuntu, openSUSE, and Rocky Linux.The targets were
verified as healthy, and their performance metrics were successfully
displayed in Grafana.

### Conclusion 

### These problems demonstrated the importance of Linux security policies and accurate service configuration. The HAProxy issue provided practical experience with SELinux access restrictions, while the Prometheus issue demonstrated the importance of YAML syntax validation and systematic troubleshooting. Both problems were successfully resolved without disabling essential security mechanisms or removing required project functionality. During the HTTP performance benchmark, a total of 90 HTTP requests were sent through HAProxy. The test was performed to evaluate HTTP request handling, system performance, and backend availability under concurrent traffic.

### The experiment demonstrated the behavior of the HTTP infrastructure under the tested workload.<img src="../images/image29.png"
style="width:3.70833in;height:1.68958in"
alt="Ekran şəkli 2026-11-24 205233" />HTTP Benchmark Failures Caused by Network Connectivity

**Problem:**During the initial HTTP parallel load test, 100 requests
were sent through HAProxy using 10 concurrent workers. Only 90 requests
succeeded, while 10 failed due to timeouts. All successful responses
came from the Rocky Linux backup server.

**Diagnosis:**Further investigation revealed a network connectivity
issue between the openSUSE monitoring server and the Ubuntu primary
server. An SSH connection attempt returned the error No route to host.

**Solution:**The Ubuntu Host-Only network interface, IP configuration,
network connectivity, and SSH service were checked. After connectivity
between Ubuntu and openSUSE was restored, the HTTP benchmark was
repeated.

**Result:**The repeated benchmark completed successfully with 100
successful requests, zero failures, and a throughput of approximately
79.64 requests per second. Ubuntu was again serving as the primary HTTP
backend.

Terminal opensuse :

No route to host

Then ubuntu

ip -4 addr show enp0s8

ping -c 4 192.168.56.102

sudo systemctl is-active ssh

##  13. Security Considerations

Security is an important aspect of the Multi-Node Linux Self-Healing,
High Availability and Infrastructure Monitoring System because the
infrastructure involves remote communication, automated service
management, and centralized monitoring across three Linux servers.

Several security measures were implemented to protect remote access,
restrict administrative permissions, and control network communication.

### 13.1. SSH Key-Based Authentication

Secure Shell (SSH) was used for remote administration and communication
between the Linux servers.

SSH key-based authentication was configured between the openSUSE
monitoring server and the Ubuntu and Rocky Linux application servers.

This allowed the central monitoring system to execute authorized remote
commands without requiring interactive password entry.

SSH also encrypts communication between the servers, protecting commands
and authentication data during transmission.

### 13.2. Restricted Administrative Permissions 

### The central self-healing monitor requires permission to restart applications when failures are detected.Instead of providing unrestricted administrative access, specific sudo permissions were configured for the monitored application services.The authorized users could start and restart designated systemd services, such as: demo-app.service on Ubuntu. rocky-demo.service on Rocky Linux.This approach follows the Principle of Least Privilege, which recommends granting only the permissions necessary to perform an intended operation.

### 13.3. Firewall and Network Security

The infrastructure uses a VirtualBox Host-Only Network with the subnet
192.168.56.0/24.This provides a private communication environment
between the three Linux virtual machines and the Windows host.Firewall
rules were configured to restrict unnecessary network access.For
example, Rocky Linux was configured to allow Prometheus Node Exporter
traffic on TCP port 9100 from the openSUSE monitoring server.The
permitted source address was restricted to:

192.168.56.102/32

This reduced the exposure of system monitoring metrics to other network
sources.

<img src="../images/image30.png"
style="width:5.76597in;height:0.98819in"
alt="Ekran şəkli 2026-11-24 220519" />

### 13.4. SELinux Security Enforcement

SELinux was maintained in Enforcing mode on the openSUSE monitoring
server.

During implementation, HAProxy initially encountered a port-binding
restriction when TCP port 8081 was selected. Instead of disabling
SELinux, the HAProxy listening port was changed to TCP port 8008, which
was compatible with the existing security policy. This demonstrated the
importance of maintaining operating system security controls while
configuring infrastructure services.

### 13.5. Secure Access to Grafana

Grafana was installed on the openSUSE monitoring server and configured
to listen on TCP port 3000.

The monitoring dashboard was accessed from the Windows host through SSH
local port forwarding.

The following command was used:

ssh -N -L 3000:127.0.0.1:3000 MONITOR@192.168.56.102

The dashboard was then accessed through:

http://127.0.0.1:3000

The initial administrator password was also changed. Using an SSH tunnel
provided encrypted transport for the remote Grafana session without
requiring direct access to Grafana through a publicly exposed dashboard
endpoint.

### 13.6. Resource Isolation and Service Protection

Linux control groups were used to restrict resource consumption on Rocky
Linux.

The rocky-demo.service application was configured with:CPUQuota=50%
MemoryMax=256M

These settings limit the amount of CPU time and memory available to the
service.

Although resource restrictions are primarily resource management
mechanisms, they can also help reduce the impact of applications that
consume excessive system resources.

The memory stress test demonstrated that the Linux kernel could
terminate a process that exceeded its assigned memory limit.

However, resource restrictions alone do not provide complete protection
against denial-of-service attacks.

### 13.7. Remaining Security Risks Despite the implemented security controls, several risks remain.

**1. Central Monitoring Server Compromise**

The openSUSE server has authorized SSH access to other machines.

If this server or its private SSH keys were compromised, an attacker
could potentially misuse its permitted remote operations.

**2. Unencrypted HTTP Communication**

The primary and backup HTTP applications communicate with HAProxy
through HTTP rather than HTTPS.Consequently, application traffic is not
protected by TLS at the HTTP layer.

**3. Monitoring Endpoint Exposure**

Prometheus Node Exporter exposes system information through its metrics
endpoint.

Improper firewall configurations could allow unauthorized users to
access infrastructure metrics.

**4. Single Point of Failure**

The central openSUSE server hosts HAProxy, Prometheus, Grafana, and the
self-healing monitor.

A failure or successful attack against this node could disrupt several
infrastructure functions simultaneously.

**5. Software Vulnerabilities and Configuration Errors**

Outdated packages, incorrect file permissions, or improperly configured
SSH and sudo permissions could introduce security vulnerabilities.

### 13.8. Recommended Security Improvements

For a production environment, the following improvements would be
appropriate:

> Implement HTTPS/TLS for HTTP applications and monitoring interfaces.
>
> Apply regular operating system and software security updates.
>
> Strengthen SSH key management and periodically review authorized
> access.
>
> Introduce centralized security auditing and log monitoring.
>
> Restrict network access to monitoring and administrative services.
>
> Implement backup and recovery procedures for important configuration
> files.
>
> Deploy a redundant management node to reduce the impact of a central
> server failure.

### 13.9. Conclusion

The project implemented several important Linux security mechanisms,
including SSH key-based authentication, restricted sudo permissions,
firewall rules, SELinux enforcement, and secure access to Grafana
through SSH tunneling.These measures improved access control and reduced
unnecessary network exposure within the virtualized laboratory
environment.However, additional controls, particularly HTTPS, security
auditing, stronger infrastructure redundancy, and continuous
maintenance, would be required before deploying the system in a
production environment.**Overall, the project demonstrates the
importance of integrating security controls with automated system
administration and monitoring.**

## 14. Conclusion

The **Multi-Node Linux Self-Healing, High Availability and
Infrastructure Monitoring System** was successfully implemented using
three Linux virtual machines: Ubuntu Server, openSUSE Leap, and Rocky
Linux. The main objective was to demonstrate practical Operating Systems
concepts through automated service recovery, high availability, resource
management, and centralized monitoring.

### 14.1. Project Results The system successfully demonstrated the following capabilities:

> **Automatic Self-Healing:** Failed and unresponsive applications were
> detected and recovered using Python, SSH, and systemd.
>
> **High Availability:** HAProxy automatically redirected HTTP traffic
> from Ubuntu to Rocky Linux when the primary backend failed.
>
> **Resource Management:** Linux cgroups enforced CPU and memory
> restrictions. The CPU throttling test measured 49.5% CPU usage under a
> 50% quota.
>
> **Centralized Monitoring:** Prometheus and Grafana monitored CPU, RAM,
> disk usage, network traffic, and service availability across three
> Linux servers.
>
> **Performance Testing:** In the initial benchmark, 90 out of 100 HTTP
> requests succeeded. After network connectivity was restored, a
> repeated test achieved 100 successful requests.

Automatic recovery tests measured **3.407 seconds for Rocky Linux** and
**7.110 seconds for Ubuntu Server**.(these are not same as ones
whosescreenshots are showed because it was tried in many times)

### 14.2. Achievement of Objectives

### The main project objectives were achieved within the laboratory environment. The system successfully integrated automated application recovery, heartbeat monitoring, HTTP failover, CPU and memory management, secure remote administration, and infrastructure monitoring. However, the architecture still has limitations, including dependence on the central openSUSE server and SSH communication.

14.3. Knowledge and Skills Gained

The project provided practical experience in Linux system
administration, systemd service management, CPU scheduling, memory
allocation, process signals, networking, and automated recovery.It also
improved practical skills in configuring HAProxy, Prometheus, Grafana,
SSH, firewall rules, and SELinux security policies.

14.4. Final Conclusion

Overall, the project successfully demonstrated how fundamental Linux
operating system mechanisms can be combined to build a functional and
partially fault-tolerant infrastructure.**The project achieved its main
objectives and provided valuable practical experience in process
management, resource control, system reliability, monitoring, and Linux
administration.**
