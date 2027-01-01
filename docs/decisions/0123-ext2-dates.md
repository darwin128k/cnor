# 0123: Report the dates of ext2

ext2 stores when the contents of an object were last changed. The provider now reports
this time in `cnor_fs_metadata_t`, for a single path and in listings, as FAT does since
decision 0121. The root of the volume has an inode and therefore a date too.

## Conversion

The inode holds seconds since 1970 as a signed 32-bit word, so dates from 1901 to 2038
are possible. `lh_timestamp_to_datetime` of LH turns them into a date. Zero counts as
unknown: it is the value of an inode that nobody dated, and 1970 would look like a real
answer.

Decision 0121 expected that the conversion of the PL031 driver had to be shared first.
That is not necessary. The driver counts years in a loop, because the function of LH
divides 64-bit numbers and native targets have no runtime for that. The ext2 provider
divides 64-bit numbers itself and is not part of any kernel, so it uses LH directly. The
driver stays as it is.

## Limits

- No QEMU kernel mounts ext2, so the shell cannot show these dates yet. The provider
  would first have to work without 64-bit division.
- ext2 dates are in UTC, FAT dates follow the local clock of whoever wrote them. The
  metadata does not tell them apart.
- Inodes of 256 bytes may hold two more bits for years after 2038, written by newer
  drivers. They are ignored, and such a date appears 136 years or a multiple too early.

## Verification

- A focused test covers files, directories and the root, both ends of the signed word,
  the last second before 1970, a leap day, an inode without a date, and the same times in
  a listing.
- Two volumes made by `mke2fs` with inodes of 128 and 256 bytes were read by hand. All
  four dates, set with `touch` between 1965 and 2031, are reported exactly. The case
  `cnor_fs_ext2_tests image <path>` now prints the dates of the entries.
- Linux: 548 CTest tests pass; Windows: 502 Meson tests pass. The fs tests also pass
  with the address and undefined behaviour sanitizers.
- QEMU: the disk profiles of x86 and ARM pass. The other profiles were not repeated,
  because no kernel contains the ext2 provider.
- Doxygen passes.
