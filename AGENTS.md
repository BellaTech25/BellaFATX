# Agent instructions

- Target native Windows x64 kernel filesystem driver in C using WDK; no WinFsp or mandatory user-mode application.
- Work on dev; main stays reviewed. Keep commits scoped and report actual test results.
- Never write to physical disks during development. Use synthetic images and disposable VMs. Never publish console keys, NAND dumps or game data.
- Treat disk input as hostile: validate sizes, offsets, overflow, endianness and allocation chains. No unchecked pointer casts into on-disk data.
- Keep portable parser separate from WDK integration. No writable mounts until read-only mounting, teardown and malformed-image tests pass.
- For every change document build commands, limitations and tests. Do not claim compilation or functionality without evidence.
- Review Windows driver signing, IRP ownership, IRQL, synchronization and cancellation before loading any driver.
