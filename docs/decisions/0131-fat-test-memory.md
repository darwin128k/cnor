# 0131: Fit the FAT16 mutation tests on small boards

The FAT overwrite and growth programs each held two complete FAT32-sized media, even
when running a FAT16 case. With 67072 sectors of 512 bytes, these pairs need more than
64 MiB. The DB2010 test machine has 16 MiB and therefore disabled both programs, losing
seven FAT16 overwrite cases and sixteen FAT16 growth and directory cases with them.

CMake and Meson now compose two variants of each program from the same source and case
list. The build supplies `CNOR_TEST_FAT_WIDE`; `variant.h` gives the selected suite name
and volume size. No production filesystem or storage contract changes. The 5000-sector
FAT16 media reserve only their own space, including the complete comparison copies.
The declared native memory needs are 8 MiB for FAT16 and 72 MiB for the paired FAT32
media; the single-medium FAT32 program remains at 40 MiB. Case names are unchanged.

## Verification

- Linux Release: all 558 hosted cases pass, including all 46 FAT mutation cases.
- ARM926 Versatile/PB QEMU: all 67 native images pass, including the four mutation
  images (7 + 16 cases for each format).
  The two FAT16 images also pass with QEMU RAM limited to 16 MiB.
- DB2010: the whole test image build passes; 67 images are registered, 3 FAT32 images
  disabled and the 2 FAT16 mutation images enabled. The latter occupy 5,559,260 and
  5,624,876 bytes including text, data and BSS as measured by `arm-none-eabi-size`.
  This is a compilation and memory-size result, not a run of the patched DB2010 model.
- The existing Meson composition is updated to use the same test variants; the local
  tests above use CMake. No physical flash is accessed.
- All 46 mutation case names match the previous list exactly. The formatting check
  and Doxygen pass.
