# BellaFATX development handoff

Native Windows 10/11 x64 filesystem driver, written in C with WDK. No WinFsp dependency. Development happens on dev; main is reserved for reviewed stable releases.

## Current state
`driver/BellaFATX.c` is an uncompiled registration scaffold. It refuses all volume mounts and does not parse FATX or read files. It contains no disk write implementation. Do not install on a production machine.

## Next milestones
1. Create a WDK kernel-mode filesystem project and validate compilation, SAL annotations and lifecycle in a disposable Windows VM.
2. Implement a portable, bounds-checked FATX parser with synthetic image tests; validate endianness, sector size, cluster arithmetic, directory entries and allocation chains against documented fixtures.
3. Implement read-only mounting and per-volume/file contexts, create/close/cleanup/read/query/directory operations, synchronization, cancellation, and safe teardown. Handle Xbox partition layout separately; do not assume Windows exposes Xbox partitions as ordinary volumes.
4. Implement accurate volume/free space queries from validated FAT allocation tables. Benchmark metadata reads and cache behavior.
5. Only after read-only tests pass, design crash-consistent write operations and test them against disposable images. Never use the original Xbox HDD for development.

## References
- https://free60.org/FATX/
- https://github.com/microsoft/Windows-driver-samples/tree/main/filesys/fastfat

## Safety
No raw physical disk writes, formatting, automatic repair, or production driver installation until independently reviewed. Test malformed images, arithmetic overflow, I/O errors, concurrency and dismount. No console keys, NAND dumps or copyrighted game data in this public repository.

No build or runtime tests have been performed yet. Performance is an objective, not a measured result.
