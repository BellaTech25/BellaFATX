# Roadmap

- [x] Kernel registration scaffold (not compiled).
- [ ] Portable FATX superblock parser and synthetic tests; verify against independent fixtures.
- [ ] FAT geometry and free cluster accounting: source and synthetic tests written; validation pending.
- [ ] Allocation chain traversal: bounded traversal and cycle detection written; tests pending.
- [ ] Directory entry parser: source and synthetic tests written; independent validation pending.
- [ ] Directory enumeration across cluster chains: source and synthetic tests written; validation pending.
- [ ] Windows filename mapping, resumable enumeration and directory indexing.
- [ ] Portable file reads: source and synthetic tests written; validation pending. Optimize repeated chain traversal before kernel integration.
- [ ] Retail Xbox 360 Content and Compatibility partition probing: source and synthetic tests written; independent validation pending.
- [ ] Safe volume exposure to Windows, other disk layouts and sector sizes.
- [ ] WDK build and disposable VM driver registration tests.
- [ ] Read-only mount, file reads, enumeration and volume queries.
- [ ] Malformed-image, concurrency, cancellation and dismount tests.
- [ ] Crash-consistent writes on disposable images; cache FAT metadata and benchmark small files.
- [ ] Benchmark identical small-file workloads in empty and populated directories; measure metadata reads, latency and throughput; control free space and file sizes. Investigate directory indexing and coherent metadata caching.
- [ ] Reproduce repeated slowdown near 76% of identical 1907-file copy into different destination directories; control file sizes, source order, free space and allocation state; collect physical I/O counters. No root cause established.
- [ ] Independent review, signing and release. No physical disk write support before these gates.
