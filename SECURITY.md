# Security Policy

## Reporting a vulnerability

Please report security problems privately through GitHub's private vulnerability
reporting: open the repository's Security tab and choose "Report a vulnerability".
Do not open a public issue for a vulnerability.

You can expect an acknowledgement within a few days. Fixes ship as a new release;
nodes that have `auto_update` on pick the release up on their next update check.

## Scope

This repository is a build of the ESPresense firmware with one added setting
(`net_lost_reboot`). Vulnerabilities in the upstream firmware that are not specific
to this build are best reported upstream at https://github.com/ESPresense/ESPresense
as well, so every fork benefits.
