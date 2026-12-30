# 0064 — Read-only metadata and directory listing in the shared filesystem contract

## Decision

The native filesystem contract in `cnor/fs.h` gained two optional callbacks:

- `stat` reports the kind and the length of one path without opening it;
- `readdir` reports one entry of a directory by its position.

Both are optional. A null callback means that the provider has no such
operation, and the layer above simply reports nothing. The five required
callbacks, the open-file model and the block contract are unchanged, so a
provider written before this decision keeps working without a single edit.

The layer above the provider is the virtual filesystem. `cnor_vfs_stat` and
`cnor_vfs_readdir` route an absolute path to the mounted provider and pass the
path relative to the mount. The root of a volume is the empty relative path;
the mount name itself is the path of the root. A position beyond the last
entry of a directory is not an error of the medium: the callback returns false
and the caller ends the listing.

Names cross the contract in UTF-8, with the byte length beside them. One name
holds at most 255 UTF-16 code units, which needs at most 765 UTF-8 bytes, so
the buffer of one listed entry is `CNOR_FS_NAME_BYTES`, 766 bytes with its
terminator. The UTF-16 to UTF-8 conversion itself is a foundation mechanism,
`cnor_text_utf16_to_utf8`, because a second consumer needs it and the
conversion belongs to no filesystem.

Two providers implement the new callbacks:

- the FAT provider resolves a relative path component by component, reusing
  the existing lookup, and reports the metadata of the last component. Its
  listing walks the directory chain once per position and reports each live
  record: deleted records, volume labels, reserved records, long-name records
  and the links to the current and the parent directory are not entries of
  their own. A record with a valid long name is reported under that name, in
  the case stored on the medium; a record without one is reported under its
  normalized 8.3 alias, such as `EMPTY.TXT`;
- the extent backend derives its directories from the prefixes of its
  pre-provisioned paths, so `bin/test` makes `bin` a directory containing
  `test`. The same name is never reported twice.

Both providers were left independent of each other. The FAT adapter knows
nothing about the extent backend, the extent backend knows nothing about FAT,
and neither knows about a partition format.

### Long-name records

The VFAT long-name handling was rewritten around three checks that the earlier
code did not make. A sequence is accepted only when every record of the
sequence is present, in descending ordinal order, with one shared alias
checksum, and with the name ending in a terminator that lies in the last
record of the sequence followed by the expected padding. A name that fills
whole records without a terminator is accepted only when the filled capacity
stays within the maximum name length. A long name is therefore either complete
and consistent or absent, and the short alias is used when it is absent.

One detail of the on-disk layout was confirmed against an independently
created image: in a long-name record the bytes 20 and 21 carry name
characters, not the high word of the first cluster. Only the low cluster word
is reserved there, and only that word is checked. The earlier interpretation,
which also read the high word, rejected every long name.

## Boundaries

- The common block contract is untouched and knows nothing about filesystems.
- The filesystem contract stays free of format knowledge: the kinds of object
  and the shape of a name are generic, and every format keeps its own
  vocabulary behind the provider.
- The providers remain read-only. Neither the new callbacks nor the rewritten
  long-name handling write to the medium.
- The listing is positional and has no cursor. A caller that walks a directory
  asks for the next position and stops when the provider reports nothing.
- The FAT provider reports the length of a regular file from the 32-bit size
  field of the directory record. A file larger than four gibibytes is not
  supported by this subset and is not guessed.
- The ext2 driver of the next stage will use the same contract and will not
  change it.

## Verification

- 4 new tests: `fat16.listing`, `fat32.listing`, `vfs.listing` and
  `text_utf16.transcode`.
- The FAT16 listing reports the directory `BIN`, the file `EMPTY.TXT` and the
  file `ROOT.TXT` of the fixed root, and the file `FRAG.TXT` of the
  subdirectory, and reports nothing beyond the last entry. The volume label
  of the root is not an entry.
- The FAT32 listing reports the long name `Long name across cluster.txt`
  across a cluster boundary, the directory `Long Folder`, the file
  `EMPTY.TXT` and the file `HIGH.TXT`, and reports the supplementary-plane
  name `Тест 😀.txt` of the subdirectory as 17 UTF-8 bytes.
- The extent listing reports the directory `bin` and the file `readme` of the
  root, and the file `test` of the directory `bin`.
- The metadata of a file, a directory and the root are checked for all three
  providers, and a missing path is rejected.
- The transcoding test covers a mixed string, a lone high surrogate, an
  insufficient buffer, null arguments and an empty range, and checks that a
  rejected range leaves the output untouched.
- Aggregate suite 462/462 with the 458 pre-existing tests unchanged.
- Standalone builds of the foundation and filesystem projects configure and
  compile on their own.

The documentation target could not be validated in this environment: no
Doxygen executable is installed, and installing one was out of scope. The new
public headers and functions carry the required documentation blocks, but the
`cnor_docs` target still has to run in an environment with Doxygen before the
change is considered fully documented.
