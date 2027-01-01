# 0120: Date files with the real-time clock

Every file and directory that CNOR created carried the date 1 January 1980. The QEMU
boards have a battery-backed clock, and changes on `/disk` now carry its time.

## Contract

`cnor_fs_clock_t` belongs to the filesystem component: one callback that fills an
`lh_datetime_t`, and its state. It is a wall clock and has nothing to do with the
logical ticks of `cnor/time/source.h`, which order deadlines and never jump.

The contract knows no time zone. FAT stores local time by convention, and CNOR stores
what the clock shows. The interactive targets therefore start QEMU with the local time
of the host.

`cnor_fs_fat_stamp_enable` adds a clock to a writable volume. Without it nothing
changes: new files get the first date, and existing dates stay.

## When a date is stored

- A new file or directory gets its creation time, with a resolution of one second, and
  the same time as its last write. The `.` and `..` records of a directory get it too.
- A new length is stored in the same write as its time.
- Writing within a file only marks it, and closing it stores the time. A record write
  after each block of data would double the traffic on the medium. After a crash
  before the close the contents are new and the time is old.
- Renaming, moving and reading change no date. The last access is set only
  together with the last write.

A time that cannot be stored does not keep a file open, because its contents are
already safe. If the clock fails, or shows a year that FAT cannot express (outside 1980
to 2107), the volume behaves as without a clock.

## Drivers

Both are only read, never set, and their callback fits the contract directly.

- `adapters/hardware/x86/rtc` reads the PC clock. It waits for the end of an update and
  accepts a time once two readings agree. It understands decimal-coded and binary
  numbers and both clock faces, and refuses a clock whose battery was empty. The
  century register is only a convention, so a value other than 20 or 21 counts as 20.
- `adapters/hardware/arm/pl031` converts the seconds since 1970 of the Versatile board.
  `lh_timestamp_to_datetime` would do that, but divides 64-bit numbers, for which
  native targets have no runtime. The driver counts years and months with the
  calendar functions of LH instead.

These functions share object files with others that do need the 64-bit division. LH is
therefore compiled with one section per function for native targets, and kernels with a
disk are linked with `--gc-sections`, as signed modules already were.

## Limits

- Listings of the shell do not show dates, and programs cannot ask for the time.
- The clock cannot be set from CNOR.
- There is no driver for the clock of the DB2010.

## Verification

The PL031 test compares the first and the last second of every day until 2106 with the
64-bit conversion of LH. The PC clock runs on simulated ports: both number formats, both
clock faces, a new year in the middle of a reading, endless updates and wrong digits.
Tests on FAT16 and FAT32 compare packed dates with values calculated by hand, and cover
every operation above, a failing medium and unusable times.

In QEMU both boards start with a fixed time in 2026 and restart with another one in 2027.
`mcopy` then reads the second time from a file that was created in the first session.

- Linux: 542 CTest tests pass; Windows: 496 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
