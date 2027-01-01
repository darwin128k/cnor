# 0119: Create long names on FAT

CNOR could read VFAT long names but only create names of the 8.3 form. Creating a
file, creating a directory and renaming now accept any supported name, up to 255
UTF-16 units.

```text
cnor> write "/disk/My long notes.txt" two words
cnor> mv "/disk/My long notes.txt" "/disk/A directory/My other notes.txt"
```

Contracts, system calls and permissions do not change. In the shell a path with
spaces is put in quotation marks.

## When a long name is stored

A name that fits 8.3 with its base and its extension each in one case is stored
as before, in a single record. Every other name gets long-name records and a short
name for systems that know nothing else:

- `Mixed.txt` fits 8.3 apart from its case and is stored as `MIXED.TXT`.
- Any other name is reduced and numbered, as in `MYLONG~1.TXT`. The lowest number that
  the directory does not use yet is taken. One pass over the directory
  examines 32 numbers.

Two small targets hold the independent parts: `cnor_fs_fat_alias` derives, numbers and
recognizes short names, `cnor_fs_fat_lfn_encode` builds one long-name record at a time.
Neither stores the name as a whole, because kernel stacks are small.

## Order of the updates

A long name needs up to 21 consecutive free records. They may be deleted ones, lie
behind the end of the directory, or continue in clusters that are added for them.

Records behind the end can hold garbage of other systems. The one after the run
therefore becomes the new end first, and the others are marked as deleted. Then the
long name is written, and the record that makes it valid last. An interruption can
leave parts of a long name without a record, which every reader ignores and a
filesystem checker removes. After a single failed write the adapter deletes them
itself.

Renaming to a name with long-name records cannot happen in place. It works like a
move: the new record is stored first and the old one is erased last. What decision
0118 says about an interrupted move applies here as well.

## Limits

- Case is ignored only for ASCII letters. `Ä` and `ä` are two names for CNOR, but one
  for other systems.
- A change of only the case is still refused.
- The fixed FAT16 root cannot grow, so long names fill its records sooner.
- The command line of the shell accepts ASCII only; a listing shows all names.
- A path of a system call has at most 127 bytes.

## Verification

Focused tests derive and recognize aliases, and encode names of every length from 1
to 255, which the existing decoder reads back. Tests on FAT16 and FAT32 cover numbering
beyond one pass, holes that are too short, garbage behind the end, names across
clusters, a full root and renaming in both directions. Creation, renaming and moving
run with every single write failing in turn, and with all writes stopped from every
point on: no foreign name ever appears, and a renamed file keeps its contents.

Tests with external images create 80 long names and remove every third one.
`fsck.fat -n` then finds nothing to repair, and `mcopy` finds files by their long and
by their generated short names. In QEMU the second session creates a long name, and
`mcopy` finds it on the disk afterwards.

The session of the smoke test grew beyond the input queue of the kernel, which
then drops the rest. The script now refuses such a session with a clear message.

- Linux: 535 CTest tests pass; Windows: 494 Meson tests pass. The tests of the fs,
  sys and platform projects also pass with the address and undefined behaviour
  sanitizers.
- QEMU: every x86 and ARM Versatile profile, signed modules included, and the
  NOR XIP profile pass; the disk also together with FAT32 modules.
- DB2010 is only compiled; it was not run on a device.
- Doxygen passes.
