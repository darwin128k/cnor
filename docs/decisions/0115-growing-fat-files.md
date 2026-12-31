# 0115: Create, extend and shorten files on FAT

Until now a FAT volume could only overwrite bytes that a file already had. Files
can now be created, extended and shortened, from the kernel and from a program.

## Contracts

`cnor_fs_t` has two more optional operations, `create` and `resize`. A provider
without them behaves as before. `create` makes one empty regular file in an
existing directory and does not open it. `resize` sets the length of an open
writable file; added bytes read as zero. `write` still never moves the end of a
file: a writer first asks for the length and then fills it. The VFS passes both
through as `cnor_fs_vfs_create` and `cnor_fs_vfs_resize`.

| Call | Number | Arguments |
| --- | --- | --- |
| file `CREATE` | `0x116` | path, zero |
| file `RESIZE` | `0x117` | file token, new length |

A program needs write permission for the path. One `RESIZE` adds at most 64 KiB,
because the kernel fills the new bytes itself. A file permission can now cover
everything below a directory, for files that do not exist yet. Permissions add up:
a path is accessible as soon as one of them allows it.

## FAT

Three small targets extend the overwrite adapter: `cnor_fs_fat_allocation` changes
the allocation table, `cnor_fs_fat_resize` and `cnor_fs_fat_create` use it. A
composition enables the last two separately on a writable volume.

The order of the updates decides what an interruption can leave behind:

- Extending first clears the new clusters and the unused rest of the last one, then
  links them, and stores the new length last.
- Shortening stores the length first and releases the clusters afterwards.

So a file never shows data that belonged to another one. An interruption can leave
clusters without an owner, a chain that is longer than its file, or table copies
that differ. CNOR refuses such a file instead of guessing, and a filesystem checker
repairs it. After a single failed write the adapter takes its own changes back.
Every step ends with a flush of the medium.

The adapter also maintains the free-cluster count of FAT32 and the reserved bits of
its table entries.

## Limits

- New names must fit 8.3, with the base and the extension each in one case. The
  case is kept in the flags that other systems use and is now also shown by a
  listing. Long names can be read but not created.
- No directories are created, and nothing is deleted or renamed.
- The fixed FAT16 root cannot grow; other directories can.
- There is no clock, so new files carry 1 January 1980.
- A file that is open twice keeps its length.
- There is no journal.

## Verification

Sixteen hosted tests on FAT16 and FAT32 media, whose free clusters are filled with
garbage, cover names, growth, truncation, full directories and a full disk. Two of
the cases fail every single write in turn, and stop all writes from every point on,
as a power failure does. After each run the file is refused, unchanged or complete,
and never shows garbage.

The tests with external images create 81 files, grow one of them in 40 steps and
shorten it. `fsck.fat -n` then finds nothing to repair, and `mcopy` reads the same
bytes. One hosted test covers the system calls and the directory permission.

The results of the complete checks are listed in decision 0116, which was verified
together with this one.
