# 0055 — Opt-in fixed-length FAT overwrite

## Decision

Keep the native filesystem and block interfaces unchanged. Add one separately
selectable library, `cnor_fat_write`, under the fs subproject:

```text
VFS / native filesystem contract
       |
       +-- cnor_fat16 or cnor_fat32 (read-only by default)
       |
       +-- cnor_fat_write (explicit writable composition)
                |
                +-- cnor_fat (lookup, geometry and chain)
                +-- cnor_block_bytes (read-modify-write)
                +-- cnor_block (synchronous write and flush)
```

All portable mechanisms retain caller-owned scratch and slots, with no heap,
board, core, runtime or device dependency. The writer uses the same lookup
and exact chain validation as the readers. The shared chain-seek helper avoids
a second offset-to-cluster traversal implementation.

The original FAT16 and FAT32 initializers remain read-only, even if the
underlying provider supports writes. The new initializer explicitly selects
FAT16 or FAT32, requires both a block writer and flush, and requires the
actual filesystem extent and provider partition bounds to be block aligned.
A native slot records its granted access mode. Writes to a read-only file
attribute or read-only cookie are rejected, as are reads from write-only
cookies. VFS still owns its own handle lifetime and position.

The writer accepts only a range wholly within the existing file length.
Before any data write it validates the complete exact terminating chain,
including mirrored FAT agreement when applicable. It follows fragmented
clusters and uses the existing checked byte-range adapter to preserve
neighboring bytes in partially modified blocks. It flushes through the
provider before reporting nonempty success. Range or preflight failure
does not call the writer; an I/O or flush failure can leave partial changes,
reports failure without changing the native result count, and does not
advance the VFS file position. On success no allocation entry, directory
record, file length, timestamp or archive attribute changes.

## Boundaries

This is an experimental overwrite-only adapter for trusted, clean,
independently consistency-checked media. The caller must guarantee exclusive
access and no cross-linked allocations (including directory clusters).
Validating a single exact chain does not prove that no other file or
directory owns its clusters. This is not a full FAT consistency checker,
journal, crash-atomic transaction, allocation, growth, truncation,
creation, deletion or rename mechanism. Provider flush semantics determine
persistence; RAM remains volatile. The real Memory Stick PRO transport
remains read-only, as do the existing boot smoke mounts. No physical
storage device is written by these tests.

## Verification

- Fourteen new hosted cases, seven per variant: explicit policy, bounds and
  access mode, fragmented overwrite across a cluster boundary, 4 KiB
  logical blocks, corruption preflight, partial write failure and flush
  failure. FAT32 includes a cluster above 65535. Whole-image comparison
  includes unrelated files, metadata, slack and partition guard bytes.
- Both independently formatted FAT16/FAT32 images are checked before
  overwrite, read through CNOR, written through VFS across allocation
  boundaries, remounted read-only, and checked by `fsck.fat -n` and
  `mcopy` against independently constructed expected contents. Both 512
  and 4096 byte provider blocks are covered.
- 431/431 aggregate tests, including the two external images, real Linux
  W^X and RFC 8032 Ed25519 tests. 427 ordinary tests pass under ASan/UBSan
  (leak detection disabled). Standalone fs 77/77. Minimal core still builds
  exactly its original six libraries without a filesystem dependency.
- The write library cross-compiles independently for x86 and ARM926.
  Existing FAT16 and signed FAT32 ELF/two-module QEMU smoke compositions pass
  on both architectures with the read-only provider, not the overwrite adapter.
- W810i DB2010 signed Release card/LCD/keypad/user-service smoke passed:
  6646 sectors read, 6656 commands, zero writes and unchanged card, two keypad
  interrupts and all 38720 panel pixels exact. No physical phone was flashed.
- Doxygen and clang-format 19.1.7 pass.
