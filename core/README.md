# Portable FATX core
Initial read-only geometry parser for Xbox 360 XTAF partitions with 512-byte logical sectors. It accepts a header buffer and a partition length, not a physical disk. It is not integrated into the kernel scaffold yet.
Reference: https://free60.org/System-Software/Systems/FATX/
Build the synthetic test from repository root in an MSVC developer prompt: `cl /W4 /TC core/fatx.c tests/test_geometry.c /Fe:test_geometry.exe`, then run `test_geometry.exe`. Or use `cc -std=c11 -Wall -Wextra -Werror core/fatx.c tests/test_geometry.c -o test_geometry`.
Tests supplied but not executed. Geometry must be verified against independent images before kernel integration. No writes or physical disk access.

## Allocation accounting
`allocation.c` reads big-endian FAT16/FAT32 entries and counts free clusters, excluding reserved entry zero and alignment padding. Nonzero entries count as unavailable, including reserved or damaged allocations. It is not a filesystem consistency checker. A complete table buffer covering all data-cluster entries is required; this module does not perform disk I/O. Future kernel integration should scan once and maintain coherent cached accounting.

MSVC: `cl /W4 /TC core/allocation.c tests/test_allocation.c /Fe:test_allocation.exe` then run `test_allocation.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/allocation.c tests/test_allocation.c -o test_allocation` then run `./test_allocation`.

Tests have not been executed. Reference: https://free60.org/System-Software/Systems/FATX/.

## Cluster chains
`chain.c` counts a chain with bounded traversal and constant-memory cycle detection. Only canonical all-ones end markers are accepted pending independent format validation. The caller must supply a stable FAT buffer. Tests are written, not executed.

MSVC: `cl /W4 /TC core/allocation.c core/chain.c tests/test_chain.c /Fe:test_chain.exe` then run `test_chain.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/allocation.c core/chain.c tests/test_chain.c -o test_chain` then run `./test_chain`.

## Directory entries
`directory.c` parses individual 64-byte big-endian directory entries, with bounds checks, basic filename validation and cluster range checks. It does not enumerate directory chains, decode timestamps, or implement Windows name mapping. End/deleted marker handling and empty-file conventions require independent fixture validation. Tests supplied but not executed.

MSVC: `cl /W4 /TC core/directory.c tests/test_directory.c /Fe:test_directory.exe` then run `test_directory.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/directory.c tests/test_directory.c -o test_directory` then run `./test_directory`.

## File reads
`read.c` reads logical file ranges via a caller-provided partition-relative read callback. It validates the chain before reading, supports fragmented files, clamps to EOF and reports completed bytes on partial failure. The caller must enforce partition boundaries, buffer ownership and stable metadata; there is no physical I/O implementation. Revalidating the entire chain on every request is intentionally conservative and must be replaced with validated cached extents before production use.

MSVC: `cl /W4 /TC core/fatx.c core/allocation.c core/chain.c core/read.c tests/test_read.c /Fe:test_read.exe` then run `test_read.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/fatx.c core/allocation.c core/chain.c core/read.c tests/test_read.c -o test_read` then run `./test_read`.

Synthetic tests supplied; not executed.

## Directory enumeration
`enumerate.c` walks a validated directory chain using a caller-supplied scratch buffer and a partition-relative read callback. It visits live entries in disk order, skips deleted entries, stops on the end marker and reports completed callbacks on error. No physical I/O or Windows directory query integration is included. Geometry and FAT must remain stable; callback entry pointers are valid only during the call. Repeated full-chain validation and resumable enumeration need optimization before kernel integration.

MSVC: `cl /W4 /TC core/fatx.c core/allocation.c core/chain.c core/directory.c core/enumerate.c tests/test_enumerate.c /Fe:test_enumerate.exe` then run `test_enumerate.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/fatx.c core/allocation.c core/chain.c core/directory.c core/enumerate.c tests/test_enumerate.c -o test_enumerate` then run `./test_enumerate`.

Synthetic tests supplied; not executed.

## Retail partition probing
`partition.c` probes the documented fixed offsets for Content and Xbox compatibility partitions on retail Xbox 360 disk images, validates geometry, and translates partition-relative offsets with bounds checks. Content length is derived from supplied image size; nonstandard layouts and capacity restrictions are not supported. The callback must enforce whole-image bounds and exact reads. Header recognition alone is not proof of disk identity or consistency. No automatic device discovery or physical disk I/O.

MSVC: `cl /W4 /TC core/fatx.c core/partition.c tests/test_partition.c /Fe:test_partition.exe` then run `test_partition.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/fatx.c core/partition.c tests/test_partition.c -o test_partition` then run `./test_partition`.

Reference: https://free60.org/FATX/. Synthetic tests supplied; not executed.

## Block read adapter
`blockio.c` translates arbitrary byte-range reads to exact aligned 512-byte or 4096-byte backend sector reads using caller-owned scratch memory. The partition adapter checks device and partition bounds. The caller must serialize scratch use and provide backend-compatible alignment. On error the destination may contain partial data and must not be treated as valid. This is a conservative portable implementation: it currently reads one sector at a time; batching contiguous reads is required before performance testing. The FATX geometry parser still assumes 512-byte logical sectors; 4096-byte backend support does not establish native 4Kn FATX compatibility. No Windows kernel I/O or physical disk access is implemented.

MSVC: `cl /W4 /TC core/fatx.c core/partition.c core/blockio.c tests/test_blockio.c /Fe:test_blockio.exe` then run `test_blockio.exe`.

C11: `cc -std=c11 -Wall -Wextra -Werror core/fatx.c core/partition.c core/blockio.c tests/test_blockio.c -o test_blockio` then run `./test_blockio`.

Synthetic tests supplied; not executed.
