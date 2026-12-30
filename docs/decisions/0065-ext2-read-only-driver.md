# 0065 — A read-only ext2 driver behind the shared filesystem contract

## Decision

A second filesystem was added as an independent read-only adapter,
`subprojects/fs/adapters/storage/ext2/`. It implements the provider side of
`cnor/fs.h` exactly as that contract was left by decision 0064: the contract
itself did not change, so the virtual filesystem, the FAT providers and the
extent backend needed no edit.

The driver is split into the mechanisms an ext2 volume is made of, each in its
own header and source pair:

- `format.h` holds the on-disk constants and nothing else;
- `reader` performs a bounded read of a byte range through the block contract
  and rejects a range that leaves the volume;
- `superblock` validates the superblock and derives the geometry;
- `group` reads one group descriptor and checks that its block numbers lie
  inside the filesystem;
- `inode` reads one inode, maps a logical block through the direct, the single
  indirect and the double indirect pointers, and classifies the object;
- `directory` walks the records of one directory block by block;
- `ext2` composes the five mechanisms into the provider: `open_file`,
  `read_file`, `file_size`, `close_file`, `stat_path` and `readdir_path`.

### What is accepted

The driver supports a deliberately small subset, and it rejects everything
else instead of guessing:

- a block size of 1024, 2048 or 4096 bytes, with the cluster size equal to the
  block size;
- an inode size of 128 or 256 bytes that divides the block size;
- a revision of 0 or 1;
- the feature masks that an ordinary `mke2fs -t ext2` volume carries: compat
  `0x38` (resize inode, directory index, extended attributes), incompat `0x02`
  (file type in directory records) and read-only compat `0x03` (sparse
  superblock, large file). Any bit outside those masks, known or unknown, makes
  the volume unsupported. A volume that needs a feature this driver cannot
  interpret is therefore never read partially;
- direct blocks, single indirection and double indirection. A third level of
  indirection is reported as unsupported rather than followed;
- a hole, that is a zero block pointer at any level, is read as zeroes.

An inode is rejected when its flags request compression, encryption, inline
data, a hashed directory index or a reserved bit, because none of these can be
interpreted by this subset. Only regular files and directories are objects of
the contract: an entry whose inode is a symbolic link, a device node or a fifo
is not reported, and the listing ends there instead of skipping the entry.

A directory record must be at least the header size, aligned to four bytes,
contain a nonzero name length that fits the record, and end inside the block.
A record that fails any of these checks ends the walk of the block: a damaged
directory is never parsed past the damage.

An entry whose inode number is zero keeps its place in the block but names no
object, so it is skipped. The inode bitmap is not consulted, because a listing
is a walk of the directory records, not of the allocation state.

Names cross the contract as UTF-8, as decision 0064 requires. A name that is
not valid UTF-8 ends the listing of that directory instead of being reported
with a mangled spelling.

## Boundaries

- The driver is read-only. It writes nothing to the medium, and the block
  contract it uses is the same read-only contract every other storage adapter
  uses.
- The driver knows nothing about FAT, GPT, MBR or the virtual filesystem. It
  depends on foundation for the primitive types, the little-endian decoding and
  the range arithmetic, and on the block contract for the medium.
- Extents, the 64-bit block count, meta block groups, flexible block groups,
  hashed directories, inline data, compression, encryption and symbolic links
  are outside this subset. A volume that uses them is rejected at the
  superblock or at the inode, never half-read.
- The size of a regular file uses the high size word of the inode. The block
  count of the filesystem stays the 32-bit field of the superblock: a volume
  that needs the 64-bit block count carries an incompat feature this driver
  rejects, so such a volume is never read.
- The listing is positional and has no cursor, as the contract requires.

## Verification

- 9 new tests in `subprojects/fs/tests/src/adapters/storage/ext2/test.c`:
  `ext2.geometry`, `ext2.rejects`, `ext2.listing`, `ext2.read`,
  `ext2.indirect`, `ext2.dindirect`, `ext2.hole`, `ext2.flags` and
  `ext2.missing`.
- The fixture is built by hand in the test: 512 blocks of 1024 bytes, 16 inodes
  of 128 bytes, with a hole, a single indirect range and a double indirect
  range. It covers the geometry checks, the rejected feature bits, the rejected
  inode flags, the listing of the root and of a subdirectory, the content of a
  file across all three mapping levels, the zeroes of a hole, and a path that
  does not exist.
- The driver was checked against an independently created volume that this
  repository did not produce: `mke2fs -q -t ext2 -b 1024 -L PROBE -d src` in a
  separate environment, 16 mebibytes, 16384 blocks, 4096 inodes of 256 bytes,
  first inode 11, features `ext_attr resize_inode dir_index filetype
  sparse_super large_file`. The test binary walks that image through the
  virtual filesystem, resolves the metadata of every listed entry and opens and
  reads every regular file; it reports consistency with exit code zero.
  The case is `cnor_ext2_tests image <path>` and is run by hand, because the
  image is not part of the repository and a build must not depend on an
  external tool to pass its tests.
- Aggregate suite 471/471 with the 462 pre-existing tests unchanged.
- The filesystem project configures, builds and passes on its own: 106 tests.

The documentation target could not be validated in this environment: no Doxygen
executable is installed, and installing one was out of scope. Every new header
and source file carries the required documentation block, and every function,
parameter and result is documented, but the `cnor_docs` target still has to run
in an environment with Doxygen before the change is considered fully documented.
