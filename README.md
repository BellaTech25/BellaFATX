<p align="center">
  <img src="assets/bellafatx-banner.jpg" alt="BellaFATX — native FATX filesystem driver" width="100%">
</p>

# BellaFATX

![Status](https://img.shields.io/badge/status-experimental-orange)
![Language](https://img.shields.io/badge/language-C-blue)
![Target](https://img.shields.io/badge/target-Windows%2010%20%2F%2011%20x64-blue)
![Mode](https://img.shields.io/badge/mode-kernel-green)

BellaFATX is an experimental open-source native FATX filesystem driver for Windows. Its goal is direct Xbox storage access through the Windows I/O stack, without WinFsp or a mandatory user-mode mounting application.

> **Development warning:** No usable or signed driver is available yet. Do not install on a production system or use valuable physical disks for development.

## Architecture

```mermaid
flowchart TD
    A[Windows filesystem APIs] --> B[BellaFATX.sys - WDK filesystem driver]
    B --> C[FATX parsing and allocation core]
    C --> D[Validated block I/O]
    D --> E[Xbox volume or synthetic test image]
```

The diagram represents the target architecture, not a fully implemented stack.

## Development status

| Component | Status |
| --- | --- |
| Kernel registration scaffold | Source written; uncompiled |
| FATX geometry parser | Source written; independent validation pending |
| Synthetic geometry tests | Written; execution pending |
| Allocation chain traversal | Source and synthetic tests written; validation pending |
| Directory entry parser | Source and synthetic tests written; validation pending |
| Portable file reads | Source and synthetic tests written; validation pending |
| Directory enumeration | Source and synthetic tests written; validation pending |
| Retail Xbox 360 partition probing | Source and synthetic tests written; validation pending |
| Portable block read adapter | Source and synthetic tests written; validation pending |
| Windows volume exposure | Planned |
| Read-only mounting and enumeration | Planned |
| Free-space accounting | Portable FAT scanner written; tests and kernel integration pending |
| Write support and metadata caching | Planned |
| Signed driver release | Planned |

## Build the portable core tests

From the repository root in an MSVC developer command prompt:

```bat
cl /W4 /TC core/fatx.c tests/test_geometry.c /Fe:test_geometry.exe
test_geometry.exe
```

Alternatively, with a C11 compiler:

```sh
cc -std=c11 -Wall -Wextra -Werror core/fatx.c tests/test_geometry.c -o test_geometry
./test_geometry
```

These commands compile the portable test harness, **not the kernel driver**. WDK project integration is pending.

## Development workflow

Use the `dev` branch for development. Reserve `main` for reviewed stable releases.

- [Agent instructions](AGENTS.md)
- [Roadmap](ROADMAP.md)
- [Development handoff](HANDOFF.md)
- [Portable core](core/README.md)

All early tests must use synthetic images and disposable Windows virtual machines. No physical disk writes until the read-only path and subsequent write consistency tests are validated.

## License

See [LICENSE](LICENSE).
