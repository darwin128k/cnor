# 0116: Disks that keep their files

The command shell can now use a disk whose files survive a restart. QEMU offers it
as an IDE disk on x86 and as an SD card on ARM Versatile.

```text
cnor> write /disk/notes.txt first line
cnor> append /disk/notes.txt second line
cnor> exit
```

After the next start:

```text
cnor> cat /disk/notes.txt
first line
second line
```

## Drivers

All of them end in the existing block contract, so the filesystem does not know
which one is below it.

- `adapters/hardware/x86/ata` drives the first disk of the primary ATA channel
  through ports. It uses 28-bit sector numbers, so 128 GiB are visible, and
  passes a flush on to the cache of the disk.
- `cnor/fs/sd/card.h` in the fs project is the SD card protocol: identification,
  capacity and single-block transfers for standard, high and extended capacity. It
  knows only a small host controller contract, `cnor/fs/sd/transport.h`.
- `adapters/hardware/arm/pl181` is such a host controller.

They poll. Every wait is bounded, and a missing disk is recognized at the start.

## Composition

`CNOR_QEMU_USE_DISK=ON` requires the shell. The board looks for the disk and
recognizes a FAT32 or FAT16 volume that fills it without a partition table. The
volume is mounted at `/disk`. Without a disk, or with another format on it, the
shell runs as before and `/disk` stays empty.

The shell may write everywhere below `/disk` and has two new commands: `write`
replaces a file by one line, `append` adds one. It may also run `/disk/bin/hello`,
the first program that CNOR loads from a real disk. A program from the disk gets
the same few rights as one from the kernel image, whatever the disk contains.

`tools/make-disk.cmake` formats the image with dosfstools and mtools. The targets
`cnor_x86_shell` and `cnor_arm_shell` create it once and never overwrite it. A
smoke test always starts with a fresh one.

## Limits

- The processor waits for the disk inside the system call with interrupts masked.
  A slow disk therefore delays the timer and the console.
- One disk per board, no partitions, no change of the card while CNOR runs.
- The drivers are verified in QEMU only, not on hardware.

## Verification

Twelve hosted tests run the drivers against simulated ports, registers and cards:
transfers, addressing, absent and unsupported devices, errors and timeouts. The
simulations also reject accesses in the wrong order, such as a register write to a
busy disk.

In QEMU the smoke test starts each board twice with the same image. The first
session creates and extends a file, the second one reads it and adds a line. Then
`fsck.fat -n` checks the disk, and `mcopy` must find exactly the three lines. x86
uses FAT32 and ARM uses FAT16.

- Linux: 519 CTest tests pass; Windows: 478 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass; the disk also together with FAT32 modules.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
