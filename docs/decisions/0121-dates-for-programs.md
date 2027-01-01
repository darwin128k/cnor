# 0121: Show dates and the time to programs

CNOR dates its files since decision 0120, but only other systems could see it. Listings
of the shell now show when something was last changed, and `date` prints the time.

```text
cnor> date
2026-03-04 05:06:11
cnor> ls /disk
bin/ 2026-03-01 18:20
notes.txt 23 bytes 2026-03-04 05:06
```

## Metadata

`cnor_fs_metadata_t` has a new member, the time of the last change as an
`lh_datetime_t`. All zero means unknown: the year 1980 would look like a real answer.
`cnor_fs_metadata_set` fills in a kind and a size together with an unknown time, so a
provider without dates cannot forget the new member.

Only FAT reports a time. A record with an impossible month, day or hour counts as
undated. The root of a volume has no record and therefore no date. Extent volumes, such
as `/boot`, have none either.

## System calls

| Call | Number | Result |
| --- | --- | --- |
| clock `NOW` | `0x150` | the current date and time |
| directory `READ` | `0x130` | now also the time of the last change |

Both use the same record of eight bytes: a year of two bytes, then month, day, hour,
minute, second and a zero. The fields of a directory entry keep their places, but the
name now starts at byte 20 instead of 12. Programs have to be built again.

The clock follows the rule of the other calls: a process may read it only if it was
given one. The shell may, the programs that it starts may not. A refused call is
`DENIED`, a clock that does not know the time is `UNAVAILABLE`. The user range is
checked before the clock is touched.

`cnor/sys/user/clock.h` belongs to sys, because it connects the clock contract of the
filesystem component to a process. The shell now has the clock also without a disk.

The listing buffer of the shell was smaller than the longest possible name, which
would have ended a listing with an error. It now holds any name.

## Limits

- ext2 stores dates, but CNOR does not report them yet. They are seconds since 1970 and
  need the conversion that currently belongs to the PL031 driver.
- The time cannot be set, neither for the clock nor for a file.
- The call is a wall clock. It can jump and must not be used to measure durations.

## Verification

Focused tests read back stored times on FAT16 and FAT32, reject seven kinds of broken
records, and check the exact bytes of both calls, a record across two pages, foreign
and read-only memory, a stopped clock and a process without the permission.

In QEMU the clock of both boards starts at a fixed time. The session compares the output
of `date` and the dates of new files and directories. After a restart in another year
the old dates are still there, and new files carry the new one.

- Linux: 545 CTest tests pass; Windows: 499 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
