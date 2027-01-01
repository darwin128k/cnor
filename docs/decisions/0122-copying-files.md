# 0122: Copy files in the shell

`cp` copies a file. It is an ordinary part of the shell program and needs no new system
call. An existing target is replaced.

```text
cnor> cp /disk/notes.txt "/disk/My notes"
cnor> cp /disk/notes.txt /disk/NOTES.TXT
/disk/NOTES.TXT: cannot be replaced
```

## Order of steps

1. Open the source, then open or create the target. Nothing is lost if either fails.
2. Empty the target. FAT refuses to change the length of a file that is also open
   elsewhere, so a copy of a file onto itself stops here with its contents intact. The
   shell does not compare paths, which may differ in case or use a short alias.
3. Extend the target and fill it, in portions.
4. If this fails, for example on a full disk, remove the target. A truncated copy
   does not stay behind.

One system call extends a file by at most 64 KiB (decision 0115). The shell therefore
extends the copy in portions of that size. It now transfers 256 bytes at once, the size
of the kernel scratch, instead of 128.

## Position in open FAT files

Copying made an older cost visible. Every read followed the cluster chain from its
beginning, and every write also verified the whole chain in both tables. A file of
64 KiB took about a minute on x86.

An open FAT file now remembers the last visited cluster. A transfer at or behind that
place continues there; an earlier one starts at the beginning again. The remembered
place is dropped when the length changes, because its cluster may then belong to
another file.

The first write after opening or resizing still verifies the exact chain. Later writes
do not repeat it: the volume is exclusively owned, and a file cannot be resized through
a second handle while it is open. Corruption that appears on the medium after that
check is no longer noticed before a write, unless the affected link itself is read.

| Copied within `/disk` | x86 | ARM |
| --- | --- | --- |
| 64 KiB before | about 60 s | 18 s |
| 64 KiB | 2.4 s | 1.1 s |
| 1 MiB | 50 s | 17 s |

The times are single measurements of a whole QEMU run, including the start of the kernel.

## Limits

- `cp` copies one file, not a directory. The target must be the path of the copy, not
  the directory that receives it.
- The copy carries the time of copying, not the time of its source.
- The target is emptied first. If copying fails, its previous contents are lost.

## Verification

- A focused test on FAT16 and FAT32 writes and reads a file with interleaved clusters in
  small pieces, bounds the number of blocks read, jumps in both directions, and writes
  again after the remembered cluster has passed to another file.
- The QEMU sessions of both boards copy a program, a file from `/boot`, a short file over
  a longer one and a file of 90 KiB. `mcopy` extracts two copies, which are identical to
  the originals, and `fsck.fat` finds no damage. Refused are a file onto itself, a source
  without permission, a target under `/boot` and a missing target.
- A full disk was tested by hand on ARM: the incomplete copy is removed, the free space
  is the same as before and `fsck.fat` finds no damage.
- Linux: 547 CTest tests pass; Windows: 501 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
