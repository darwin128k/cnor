# 0118: Rename and move files and directories

An entry on a FAT volume can now get another name, in the same directory or in
another one, from the kernel and from a program.

```text
cnor> mv /disk/notes.txt /disk/old/notes.txt
cnor> mv /disk/old /disk/archive
```

## Contracts

`cnor_fs_t` has one more optional operation, `rename`, and the VFS passes it through as
`cnor_fs_vfs_rename`. Both paths must be on the same mounted volume. The new name must
not exist yet: nothing is ever replaced.

| Call | Number | Arguments |
| --- | --- | --- |
| file `RENAME` | `0x11a` | old path, new path |

A program needs write permission for both paths, and read permission for the old
one as well. Otherwise it could move a file that it may only write to a place
where it may also read.

## FAT

`cnor_fs_fat_rename` is a separate target, enabled separately on a writable volume. Open
files and read-only entries keep their names, and a directory cannot move below
itself. Files inside a moved directory may be open.

- Within one directory the name is overwritten in the existing record by a single
  write. This needs no free space. A former long name is erased afterwards; it no
  longer matches the record and is ignored until then.
- A move stores the new record first, then points a moved directory to its new
  parent, and erases the old record last.

An interrupted move can therefore leave both names, but never none. Two names that
share their clusters are dangerous: removing one of them would release the data of
the other. The volume must be repaired by a filesystem checker before further
changes. The opposite order would lose the file instead. After a single failed
write the adapter takes the new name back, so only one of them is left.

## Limits

- New names must still fit 8.3, so renaming a file with a long name shortens it.
- A change of only the case is refused, because the name already exists.
- `mv` takes the complete new path, not just a target directory.
- There is no journal.

## Verification

Hosted tests on FAT16 and FAT32 cover renaming in place, moves of files and trees, long
names, parent links and every refusal. Four kinds of renaming run with every
single write failing in turn, and with all writes stopped from every point on. The
file always keeps at least one name with its complete contents, and exactly one
after a single failure. Tests with external images move a file away and back and
move a directory with its contents; `fsck.fat -n` then finds nothing to repair, and
`mcopy` reads the same bytes. In the sys project a test covers the permissions.

In QEMU the first session moves files and a directory, and the second one finds
them after the restart. `fsck.fat -n` checks the disk afterwards.

- Linux: 529 CTest tests pass; Windows: 488 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass; the disk also together with FAT32 modules.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
