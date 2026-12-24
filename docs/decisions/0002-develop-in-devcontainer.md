# 0002: Develop in a devcontainer

- **Status:** Accepted
- **Date:** 2026-12-24

## Context

The toolchain is large and version-sensitive, and should not be installed on the host.
Development still needs USB access to flash the board and network access to the printer.

## Decision

All development happens in the devcontainer defined in `.devcontainer/`, with a pinned
ESP-IDF image. The container uses the host network and may access USB serial devices
only. It does not run in privileged mode.

## Consequences

- The host needs only Docker, VS Code and the Dev Containers extension.
- The printer is reachable over Wi-Fi exactly as from the host.
- Programs in the container can also reach services running on the host.
- The setup expects a Linux host.
- Other USB devices, such as a printer connected by cable, need an extra device rule.
