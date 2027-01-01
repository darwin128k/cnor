# 0124: Read ext2 disks in the shell

The disk of the command shell may now hold an ext2 volume instead of FAT. The kernel
recognizes the format itself; no option selects it. ext2 stays read-only.

```text
cnor> ls /disk/docs
A note.txt 17 bytes 2024-02-29 12:34
cnor> cat "/disk/docs/A note.txt"
written by Linux
cnor> rm /disk/long.txt
/disk/long.txt: cannot be removed
```

`cnor_x86_shell_ext2` and `cnor_arm_shell_ext2` start the shell with such a disk. Its
image, `<kernel>.elf.ext2.img`, is kept next to the FAT image.

## The provider on native targets

The provider was only built for hosts so far. Two things kept it out of a kernel:

- It divided 64-bit offsets by the block size. The size is a power of two, so shifts and
  masks replace every such division. `block_shift` in the parsed superblock is now the
  logarithm of the block size, as its description always said; it used to hold the
  field of the medium, which is smaller by ten. Nothing had used it.
- Two assignments of large structures became calls to `memcpy`. They now use the copy of LH.

## Seconds since 1970

Decision 0123 kept the conversion of LH for ext2 and the one of the PL031 driver
apart. In a kernel the one of LH is not usable either, because it divides 64-bit
numbers. The conversion of the driver is therefore now a small part of the fs project,
`cnor_fs_clock_seconds`, which both use. It accepts every signed or unsigned 32-bit
count, from 1901 to 2106.

It is not part of LH, since LH already offers the general conversion. Only the missing
division runtime of a native target requires this one.

## Limits

- ext2 cannot be written. The shell answers as for any other refused change.
- The limits of decisions 0065 and 0123 still apply: no journal, no extents, no symbolic
  links, and times in UTC.
- A disk with a partition table is not recognized.
- Building the disk profile now also requires `mke2fs` and `debugfs`.

## Verification

- A focused test compares the conversion with LH for the first and the last second of
  every day from 1901 to 2106, and rejects counts outside that range.
- The smoke test of the disk profiles starts the same kernel a fourth time, with a volume
  made by `mke2fs`. It lists directories, checks a date, reads a text that needs an
  indirect block, runs a program from the volume, and tries every command that would
  change it. Afterwards the image is byte for byte the same.
- The deepest chain of ext2 calls needs about 1.7 KiB of the 8 KiB supervisor stack on
  ARM, added up from the compiled frames.
- Linux: 550 CTest tests pass; Windows: 504 Meson tests pass. The fs, sys and platform
  tests also pass with the address and undefined behaviour sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
