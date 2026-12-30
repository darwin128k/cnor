# 0066 — Overflow and failure coverage for the ext2 driver and the virtual filesystem

## Decision

The robustness pass of the filesystem slice looked for wrong input, arithmetic
overflow, a failing medium and a repeated release of a resource. It found four
real defects in the ext2 driver of decision 0065, all of them in address
arithmetic, and it added the tests that hold the behaviour in place.

### Defects found and fixed

- The offset of a group descriptor was computed in 32 bits: the descriptor
  index multiplied by the descriptor size, and the descriptor table block plus
  the offset inside the block, could both wrap. The offset is now computed in
  64 bits, and the block that holds the descriptor must lie below the block
  count of the filesystem.
- The offset of an inode inside its inode table was computed in 32 bits in the
  same way, and the sum of the table block and the offset could wrap. It is now
  computed in 64 bits, with the same bound check.
- The superblock was accepted when it declared more inodes than its block
  groups can hold. Such a volume is now rejected, so an inode number can never
  name a group that does not exist.
- The read path truncated the logical block index of a file to 32 bits. A file
  whose length needs more than 32 bits of block index could therefore be read
  through an unrelated block. The read is now refused instead.

None of these fixes widens the supported subset. Every one of them rejects a
volume that could previously have been misread.

### New tests

Six cases were added to the ext2 tests, on top of the nine of decision 0065:

- `ext2.args` — null volume, block, slot array and scratch, a zero slot count,
  a slot count beyond the cookie range and beyond the size of the array, a
  scratch smaller than one logical block, a base and a length that leave the
  capacity of the medium, and a volume shorter than its own superblock;
- `ext2.overflow` — an inode count larger than the block groups hold, an inode
  count per group whose inode table cannot fit in the filesystem, an inode
  table that ends at the last block, and a group index beyond the group count;
- `ext2.failure` — a block provider that stops transferring. Initialization,
  metadata, listing, open and read all report failure, a failed open leaves
  the slot free, the size of an open file is still reported from its slot, and
  the listing works again once the medium recovers;
- `ext2.mechanisms` — the null arguments and the boundary values of every
  mechanism directly: superblock parsing, group descriptors, inode reading,
  block mapping including a third level of indirection, object kind, the three
  directory walks and the bounded read;
- `ext2.slots` — exhaustion of the four open-file slots, reuse of a slot after
  a close, a second close of the same file, and dead cookies passed straight to
  the provider callbacks;
- `ext2.corrupt` — an entry without an inode is skipped, while a zero record
  length, an unaligned record length, a zero name length, a name longer than
  its record, a record that leaves its block, a name that is not UTF-8, an
  entry that points at a missing inode and a hole in a directory all end the
  listing instead of being interpreted. A block pointer outside the filesystem
  makes the inode unreadable.

Two cases were added to the virtual filesystem tests:

- `vfs.arguments` — the null and out-of-range arguments of every entry point,
  an incomplete provider, a mount that is already mounted, an unknown access
  mode and a position beyond any directory;
- `vfs.release` — a second close of a file, an operation on a closed file, a
  second unmount of a withdrawn mount, and the reuse of that mount.

## Boundaries

- The filesystem contract and the block contract are unchanged. The fixes are
  inside the ext2 adapter and touch nothing else.
- The driver stays read-only, and a failed operation still leaves the caller
  storage untouched: a failed open does not occupy a slot, and a failed read
  does not advance the cursor of the virtual filesystem.
- The new tests are hosted tests. They exercise the mechanisms and the
  provider through the same contracts the kernel uses, but they are not
  hardware or boot tests.

## Verification

- Aggregate suite 479/479, with the 471 tests of the previous stage unchanged
  and 8 new cases.
- Every project still configures, builds and passes on its own: foundation 59,
  core 133, fs 114, device 37, runtime 35, system 69 and platform 32.
- The minimal core composition (`CNOR_PROJECTS=core`) builds only the
  foundation and core archives and passes its 133 tests.
- All 479 tests pass under AddressSanitizer and UndefinedBehaviorSanitizer,
  built with GCC 13.3 and `-fsanitize=address,undefined`, with leak detection
  disabled because the tests intentionally keep caller-owned storage alive.
- No production source under `src/` or `adapters/` of any project includes a
  standard header; the search covers every portable project.
- The independently created `mke2fs` volume of decision 0065 still passes.

The native x86 scenario was run in a separate environment: an Ubuntu 22.04
installation with GCC 11.4 and its multilib support built the x86 Multiboot
target in release mode (`CNOR_BUILD_X86_MULTIBOOT=ON`), and `qemu-system-i386`
ran the `cnor_x86_smoke` target to a pass. That scenario covers kernel entry,
the timer interrupt, physical and virtual memory, exceptions, independent
address spaces, user mode with system calls and IPC, blocking IPC, user
preemption, the ELF32 process lifecycle, process cancellation, tasks,
preemption, wait and wake, and a timed sleep.

The ARM targets were verified later, with the ARM926 cross toolchain, in
decision 0068. The hosted platform tests of the multiboot, DB2010 and
Versatile adapters pass, but they are not native boot tests and are not
reported as such.

The documentation target could not be validated here either: no Doxygen
executable is installed. The changed files keep their documentation blocks and
the new test functions carry a brief, a parameter and a result, but the
`cnor_docs` target still has to run in an environment with Doxygen.
