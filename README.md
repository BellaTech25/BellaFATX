# BellaFATX

Experimental native FATX filesystem driver for Windows 10/11 x64, written in C using WDK. No WinFsp dependency. Goal: direct Xbox storage access via Windows filesystem APIs.

## Status
Early development. The kernel scaffold refuses mounts; no usable driver, installer or signed binary exists. Do not install on a production PC or connect valuable Xbox disks during testing.

## Goals
Read-only FATX access first, accurate volume statistics, Xbox partition discovery, then verified write support and metadata caching. Performance targets are not measured results.

## Development
Use `dev`; stable reviewed releases belong on `main`. See [AGENTS.md](AGENTS.md), [ROADMAP.md](ROADMAP.md) and [HANDOFF.md](HANDOFF.md). WDK build integration is pending.

## License
See LICENSE.
