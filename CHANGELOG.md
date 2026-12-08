# Changelog

All notable changes to this build are listed here. Upstream ESPresense changes are in the upstream release notes: https://github.com/ESPresense/ESPresense/releases

## Unreleased

### Added
- `net_lost_reboot` setting: restart the node when WiFi or MQTT has been lost for the configured number of minutes (0 to 1440, default 0 = off).

### Changed
- Firmware update URL points at the releases of this repository.
- Repository standard files (CI gate, issue forms, CODEOWNERS, renovate.json, SECURITY.md, NOTICE, README) added; upstream automation that does not apply to this fork removed.
