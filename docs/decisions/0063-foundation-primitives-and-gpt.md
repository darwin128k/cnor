# 0063 — Shared foundation primitives and a read-only GUID partition adapter

## Decision

Two independent changes, kept apart in one commit because the second
depends on the first.

### Foundation

The audit of the portable sources found two hand-written little-endian
32-bit decoders that reimplemented the existing `cnor_binary` mechanism:
`device/src/cnor/user/device/display.c` and
`system/src/cnor/user/file/file.c`. Both now call `cnor_binary_read_le32`.
The `cnor_fat_word` and `cnor_fat_dword` wrappers remain, because the
primary partition adapter exposes the same shape and the FAT adapter keeps
its own vocabulary; they already delegate to `cnor_binary`.

Three mechanisms were added because later work needs them and they are
genuinely reusable, not tied to one consumer:

- `cnor_checksum_crc32`: reflected CRC-32 over ordinary byte ranges, with
  an incremental interface for data that arrives in pieces. It verifies
  integrity and is not a hash, a signature or a password digest.
- `cnor_memory_bytes_equal`: exact comparison of two ordinary byte ranges.
  It is not a constant-time cryptographic comparison.
- `cnor_math_multiply_u64` and `cnor_math_align_up_u64`: checked 64-bit
  product and power-of-two alignment. A native size may be narrower than
  64 bits, so byte offsets beyond the native size range need the explicit
  64-bit form.

Each mechanism is a separate CMake target and is linked only by its
consumers. The foundation project still has no dependency on a kernel,
board, storage provider, allocator or hosted libc, and its production
sources still include no standard library header.

### GUID partition table

A new read-only adapter lives in the independent filesystem project at
`subprojects/fs/adapters/storage/gpt`. The common block contract in
`cnor/block.h` is unchanged and knows nothing about either partition
format; the adapter consumes the same block provider that the primary
partition adapter uses and is unaware of filesystems.

The adapter validates, in this order, before any partition is reported:

- the protective record, its boot signature and its protective type;
- the primary header signature and revision;
- the primary header checksum over the declared header size, with the
  checksum field itself read as zero;
- the current and backup header positions, the usable range and the entry
  array position;
- the entry count, entry size and the extent of the entry array;
- the backup header signature, its own position and its checksum;
- every entry in the array: an unused entry must reserve no extent, an
  allocated entry needs a unique identifier, an ordered extent inside the
  usable range, and no overlap with an earlier allocated entry;
- the checksum of the whole entry array.

An unsupported revision, an oversized or unaligned entry size, an entry
count beyond the supported maximum, an unknown or unallocated entry and a
damaged record are all rejected rather than guessed.

The adapter never allocates and keeps no global state. The caller supplies
the scratch block and the working storage for the validated entry ranges,
because checking that no two partitions overlap needs one range per
allocated entry. The entry array is read once, in order, through a
sequential reader that refuses to read a block outside the provider's
addressable range.

The adapter is not mounted anywhere yet and does not change any existing
boot path.

## Verification

- 9 new foundation tests: CRC-32 published vector, empty range,
  incremental equivalence, single-bit corruption, null range, byte
  equality, byte equality at its edges, checked 64-bit product and checked
  64-bit alignment at the maximum value.
- 17 new adapter tests: valid table, unallocated entry, out-of-range
  index, insufficient range storage, missing or mis-signed protective
  record, wrong header signature, unsupported revision, damaged primary
  header checksum, damaged entry array checksum, damaged backup header
  checksum, missing backup header, overlapping partitions, partition
  outside the usable range, reversed extent, unused entry that reserves an
  extent and insufficient scratch.
- The adapter test assembles its image from the published layout with its
  own checksum routine, so the adapter is never checked against its own
  writer. Two header offsets were corrected against the published layout
  during this work: the entry count is at offset 80, the entry size at 84
  and the entry array checksum at 88.
- Aggregate suite 458/458 with the 432 pre-existing tests unchanged.
- Standalone builds of the foundation and filesystem projects configure
  and compile on their own.
