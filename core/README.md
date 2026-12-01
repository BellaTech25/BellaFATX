# Portable FATX core
Initial read-only geometry parser for Xbox 360 XTAF partitions with 512-byte logical sectors. It accepts a header buffer and a partition length, not a physical disk. It is not integrated into the kernel scaffold yet.
Reference: https://free60.org/System-Software/Systems/FATX/
Build the synthetic test from repository root in an MSVC developer prompt: `cl /W4 /TC core/fatx.c tests/test_geometry.c /Fe:test_geometry.exe`, then run `test_geometry.exe`. Or use `cc -std=c11 -Wall -Wextra -Werror core/fatx.c tests/test_geometry.c -o test_geometry`.
Tests supplied but not executed. Geometry must be verified against independent images before kernel integration. No writes or physical disk access.
