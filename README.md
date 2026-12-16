<!--
SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>

SPDX-License-Identifier: GPL-3.0-or-later
-->

# pixelpings-client

## Run with systemd

Example:
```
sudo \
    systemd-run \
        --uid="$USER" \
        --gid="$USER" \
        --same-dir \
        --pty \
        --collect \
        --wait \
        --property=AmbientCapabilities=CAP_NET_RAW \
        --property=CapabilityBoundingSet=CAP_NET_RAW \
            ./build/pixelpings-client \
                --image /path/to/image \
                --log-level debug \
                --offset-x 1600 \
                --offset-y 280
```
