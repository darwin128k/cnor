# 0117: Remove files and create directories

Files on a FAT volume could be created but never removed, and only existing
directories could hold them. Both gaps are closed, from the kernel and from a
program.

```text
cnor> mkdir /disk/made
cnor> write /disk/made/a.txt kept
cnor> rm /disk/made
/disk/made: cannot be removed
cnor> rm /disk/made/a.txt
cnor> rm /disk/made
```

## Contracts

`cnor_fs_t` has two more optional operations, `remove` and `mkdir`. `remove` takes a
file or an empty directory; there is no recursive removal. `mkdir` makes one empty
directory in an existing one. The VFS passes them through as `cnor_fs_vfs_remove` and
`cnor_fs_vfs_mkdir`.

| Call | Number | Arguments |
| --- | --- | --- |
| file `REMOVE` | `0x118` | path, zero |
| file `MKDIR` | `0x119` | path, zero |

Both need write permission for the path. A permission for everything below a
directory does not cover the directory itself, so a program cannot remove the root
of its own area.

A permission to list a directory was only a path. It is now a small structure,
`cnor_sys_user_directory_grant_t`, and can also cover all directories below the
path. Without that a program could not list a directory that it has just created.
The file and the directory calls share the path comparison,
`cnor_sys_user_path_below`.

## FAT

`cnor_fs_fat_remove` and `cnor_fs_fat_mkdir` are separate targets, enabled separately
on a writable volume. `cnor_fs_fat_entry` holds what `create` and `mkdir` have in
common: checking a new name and storing its record.

The order of the updates again decides what an interruption can leave behind:

- Removing marks the record as deleted first, then its long name, and releases the
  clusters last.
- A new directory is written completely, with its entries for itself and its
  parent, before a record refers to it.

So an interruption leaves at most clusters without an owner, parts of a long name
without a record, or table copies that differ. A name never leads to released
clusters.

An open file, a read-only entry and a directory with entries are not removed.
Files with long names can be removed, although CNOR cannot create such names.

## Limits

- Nothing is renamed or moved, and new names must still fit 8.3.
- Removed data stays on the medium until its clusters are used again.
- The clusters of a file are released within one system call. A very long file
  therefore delays the timer and the console.
- There is no journal.

## Verification

Hosted tests on FAT16 and FAT32 cover both operations: open and read-only files,
directories with entries, long names, a full disk and a full directory. As in
decision 0115, every single write fails in turn, and all writes stop from every
point on. Tests with external images create nested directories and remove a
file with a long name; `fsck.fat -n` then finds nothing to repair. In the sys project
the tests cover the calls and the directory permission.

In QEMU the first session creates a directory tree and removes a file. After the
restart the second one finds the tree, empties and removes it. `fsck.fat -n` checks
the disk afterwards.

- Linux: 524 CTest tests pass; Windows: 483 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass; the disk also together with FAT32 modules.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
