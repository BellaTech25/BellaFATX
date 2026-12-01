# Roadmap

- [x] Kernel registration scaffold (not compiled).
- [ ] Portable FATX superblock parser and synthetic tests; verify against independent fixtures.
- [ ] FAT geometry, allocation chains, directory parser and free cluster accounting.
- [ ] Xbox disk partition discovery and safe volume exposure to Windows.
- [ ] WDK build and disposable VM driver registration tests.
- [ ] Read-only mount, file reads, enumeration and volume queries.
- [ ] Malformed-image, concurrency, cancellation and dismount tests.
- [ ] Crash-consistent writes on disposable images; cache FAT metadata and benchmark small files.
- [ ] Independent review, signing and release. No physical disk write support before these gates.
