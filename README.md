# Serv Dashboard

Serv Dashboard is a lightweight, self-hosted infrastructure monitoring application written in C. It provides a centralized graphical interface for monitoring the health, resource utilization and availability of networked devices.

Designed for servers, homelabs and dedicated monitoring displays, Serv Dashboard collects information through lightweight endpoint agents that operate in the background on monitored systems. The interface adapts to the resolution of the connected display.

### Features

- Real-time CPU and memory utilization
- Used and total storage capacity
- Device identification and online/offline status
- Centralized display of incoming log events
- Automatic detection of devices reporting to the dashboard
- Headless monitoring through lightweight endpoint agents

## USAGE

Serv Dashboard is installed on a central monitoring system connected to a display. Each additional system that requires monitoring runs the supporting agent, which communicates with the dashboard over the network.

The agent collects system metrics once per second. Devices appear on the dashboard as they begin reporting, and their connection status is updated according to the availability of incoming data. This allows multiple servers and networked systems to be monitored from a single interface without requiring a graphical environment on each monitored device.

### Managing the application

The dashboard runs on the monitoring host, while the agent runs in the background on each monitored device. Both components provide command-line controls for starting, stopping and removing the installed software, as well as retrieving its version.

Run the appropriate command on the system where the corresponding component is installed.

| Operation | Serv Dashboard | Supporting agent |
| --- | --- | --- |
| Start | `serv-dashboard start` | `serv-agent start` |
| Stop | `serv-dashboard stop` | `serv-agent stop` |
| Display version | `serv-dashboard --version` | `serv-agent --version` |
| Uninstall | `serv-dashboard uninstall` | `serv-agent uninstall` |

Uninstallation requires confirmation and uses APT to remove the selected package. Installing a newer package replaces the existing executable and command script through Debian's package manager.

### Installation

Select the package corresponding to the architecture of the system. Install Serv Dashboard on the monitoring host and the agent on each device to be monitored. Both are distributed as Debian packages and can be installed through APT, which resolves the required package dependencies.

| Architecture | Serv Dashboard | Supporting agent |
| --- | --- | --- |
| AMD64 (x86_64) | [Download](build/dashboard/serv-dashboard_00.02_amd64.deb?raw=true) | [Download](build/agent/serv-agent_00.02_amd64.deb?raw=true) |
| ARM64 (aarch64) | [Download](build/dashboard/serv-dashboard_00.02_arm64.deb?raw=true) | [Download](build/agent/serv-agent_00.02_arm64.deb?raw=true) |

After downloading the appropriate package, install it from the directory containing the downloaded file. APT installs the application and resolves its declared dependencies.

On the monitoring host:

```bash
sudo apt install ./serv-dashboard_00.02_$(dpkg --print-architecture).deb
```

On each device to be monitored:

```bash
sudo apt install ./serv-agent_00.02_$(dpkg --print-architecture).deb
```

### Installed files

Both components use dedicated application directories under `/usr/lib/`, with their command scripts installed under `/usr/bin/` so they can be called directly from the terminal.

| Component | Installation path | Purpose |
| --- | --- | --- |
| Dashboard | `/usr/bin/serv-dashboard` | Command-line interface |
| Dashboard | `/usr/lib/serv-dashboard/bin/core` | Compiled application executable |
| Dashboard | `/usr/lib/serv-dashboard/data/` | Persistent application information |
| Dashboard | `/usr/lib/serv-dashboard/data/version` | Installed application version |
| Dashboard | `/usr/lib/serv-dashboard/logs/` | Application log storage |
| Agent | `/usr/bin/serv-agent` | Command-line interface |
| Agent | `/usr/lib/serv-agent/bin/core` | Compiled agent executable |

## Requirements

| Requirement | Specification |
| --- | --- |
| Operating system | Debian 13 |
| Processor architecture | AMD64 or ARM64 |
| Graphics | SDL3 and SDL3_ttf |
| Font rendering | Fontconfig and DejaVu Sans |
| Network | UDP port 5500 |

The graphical and font dependencies apply only to the system hosting the dashboard. The supporting agent does not require a graphical environment or SDL libraries.

Monitored systems must be able to resolve the hostname `dashboard` to the monitoring host and communicate with it over UDP port 5500.

## Development notes

Serv Dashboard is under active development, with the current focus on expanding monitoring capabilities, improving device management, and simplifying agent deployment.

Planned features include:

- Integrated HTTP server for centralized agent distribution.
- Automated agent installation, registration and configuration.
- Centralized agent updates and lifecycle management.
- Persistent device information across application restarts.
- Expanded event logging, filtering and historical analysis.
- Wazuh integration for endpoint security monitoring.
- Support for additional Linux distributions and native package formats.
- Windows compatibility for both the dashboard and its supporting agent.
>>>>>>> 3bcdfab (v0.01 - Debian Packaging and Installation Overhaul)
