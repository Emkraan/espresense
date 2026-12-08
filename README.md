<p align="center">
  <img src=".github/homeassistant-espresense.png" width="120" alt="ESPresense Emkraan build">
</p>

<h1 align="center">ESPresense (Emkraan build)</h1>

<p align="center">
  <b>ESPresense room-presence firmware for ESP32 nodes, with a network-loss watchdog added.</b><br>
  Flash a node, set <code>net_lost_reboot</code>, and the node restarts itself when WiFi or MQTT stays down.
</p>

<p align="center">
  <a href="https://github.com/Emkraan/homeassistant-espresense/releases"><img src="https://img.shields.io/github/v/release/Emkraan/homeassistant-espresense?style=for-the-badge&include_prereleases&color=6366F1" alt="Latest release" /></a>
  <a href="https://github.com/Emkraan/homeassistant-espresense/releases"><img src="https://img.shields.io/badge/firmware-esp32%20%7C%20c3%20%7C%20c6%20%7C%20s3-6366F1?style=for-the-badge&logo=espressif" alt="Firmware binaries on GitHub Releases (no container image)" /></a>
  <a href="https://github.com/Emkraan/homeassistant-espresense/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/Emkraan/homeassistant-espresense/build.yml?style=for-the-badge" alt="Build status" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-AGPL--3.0-blue?style=for-the-badge" alt="License AGPL-3.0" /></a>
</p>

---

## Table of Contents

- [Features](#features)
- [Support](#support)
- [Requirements](#requirements)
- [Deployment](#deployment)
- [Data Volume](#data-volume)
- [Environment Variables](#environment-variables)
- [Authentication](#authentication)
- [Roles and Permissions](#roles-and-permissions)
- [Audit Log](#audit-log)
- [Local Development](#local-development)
- [Troubleshooting](#troubleshooting)
- [License](#license)
- [Credits and Attribution](#credits-and-attribution)

---

## Features

This is a build of [ESPresense](https://github.com/ESPresense/ESPresense) that keeps everything upstream does and adds one setting.

- **Network-loss watchdog** - the `net_lost_reboot` setting restarts the node when WiFi or the MQTT broker has been unreachable for the configured number of minutes (0 to 1440). The default is 0, which turns it off, so a node behaves exactly like upstream until you set it.
- **Safe with no broker** - a node with no MQTT broker configured is never penalised for the missing broker, only for lost WiFi.
- **Tested on the host** - the watchdog decision is a small pure function with unit tests that run without hardware (`test/run.sh`).
- **Same updates as upstream** - nodes on this build check this repository's releases for new firmware, and each release is rebuilt from the latest upstream tag.
- **Everything else is upstream** - BLE scanning, distance filtering, Home Assistant MQTT discovery, ESPresense Companion support, and the web portal are unchanged.

---

## Support

This build is free and open source. If it is useful to you and you would like to support development:

<p>
  <a href="https://www.buymeacoffee.com/emkraan"><img src="https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20drink&emoji=%F0%9F%8D%B9&slug=emkraan&button_colour=FF5F5F&font_colour=ffffff&font_family=Comic&outline_colour=000000&coffee_colour=FFDD00" alt="Buy Me a Coffee" height="44" /></a>
  &nbsp;
  <a href="https://www.paypal.com/ncp/payment/Z5LS6SWMFQGU4"><img src="https://img.shields.io/badge/PayPal-Donate-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" height="44" /></a>
</p>

Please also consider supporting the upstream project, whose work this build is made of.

---

## Requirements

| Requirement | Detail |
|---|---|
| ESP32 node | Any board upstream ESPresense supports: ESP32, ESP32-C3, ESP32-C6, ESP32-S3 |
| MQTT broker | Optional but normal; nodes publish presence data to it (Home Assistant's Mosquitto add-on works) |
| WiFi | 2.4 GHz network the node can join |
| Flashing | The first install needs a serial flash or the upstream web installer flow; later updates run over WiFi |

---

## Deployment

Firmware ships as GitHub Release assets, not a container image.

1. Download `esp32.bin` (or your chip's file, for example `esp32c3.bin`) from the latest [release](https://github.com/Emkraan/homeassistant-espresense/releases).
2. Update an existing ESPresense node over WiFi by sending it the release URL. Publish the URL as the payload to the node's `espresense/rooms/<room>/update/set` MQTT topic, for example `https://github.com/Emkraan/homeassistant-espresense/releases/latest/download/esp32.bin`.
3. Open the node's web portal, set `net_lost_reboot` to the number of minutes you want (15 is a good start), and save. Restart the node once so the setting is read at boot.
4. Check it: the settings page lists `net_lost_reboot`, and the node's uptime sensor resets after the restart.

To go back to stock ESPresense, send the node the upstream release URL the same way.

---

## Data Volume

Nothing is stored outside the node. Settings live in the node's own flash file system, exactly as upstream.

```
node flash
  settings   room, wifi, mqtt, net_lost_reboot, ...
```

Key behaviors: a firmware update keeps settings; the watchdog counter lives only in RAM and starts at zero on every boot.

---

## Environment Variables

This firmware reads no environment variables at runtime. Build-time variables are listed here.

| Variable | Required | Default | Description |
|---|---|---|---|
| `FW_VERSION` | No | empty | Version string baked into the firmware; set by CI to the release tag |
| `FW_BRANCH` | No | empty | Branch name baked into branch builds |
| `FW_RUN_ID` | No | empty | CI run id baked into branch builds |

---

## Authentication

The node's web portal and MQTT use whatever credentials you configure in its settings, exactly as upstream. This build adds none.

---

## Roles and Permissions

Not applicable: this is node firmware with no user accounts or roles.

---

## Audit Log

Not applicable: this is node firmware. The node logs to its serial console; restarts caused by the watchdog print `No WiFi or MQTT for N minutes, restarting`.

---

## Local Development

```bash
# Host unit tests (needs ESP-IDF v5.4 on the path)
./test/run.sh

# Build one variant
./build.sh esp32
```

See [BUILDING.md](BUILDING.md) for the full upstream build guide.

---

## Troubleshooting

**The node never restarts although WiFi is down.** `net_lost_reboot` is 0 (off) by default. Set it, save, and restart the node once.

**The node restarts about every N minutes.** WiFi or the broker is unreachable for the whole window, usually a wrong broker address. Fix the broker setting or set `net_lost_reboot` to 0 while you diagnose.

**A node went back to stock firmware.** Its update setting still pointed upstream, or `auto_update` pulled an upstream release. Re-send this repository's release URL, and keep nodes on this build on versions from this repository.

**Home Assistant still shows the old version.** The device record updates from the node's retained MQTT discovery message. Restart the node or republish discovery.

---

## License

This project is licensed under the [GNU Affero General Public License v3.0](LICENSE). See [NOTICE](NOTICE) for the upstream attribution and the list of changes.

---

## Credits and Attribution

This is a modified build of [ESPresense](https://github.com/ESPresense/ESPresense) by the ESPresense contributors, licensed AGPL-3.0. Modified by Emkraan, 2026: the `net_lost_reboot` watchdog setting and the update URL. Corresponding Source is this repository. See [NOTICE](NOTICE).
