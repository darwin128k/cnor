# 0071 — Read-only NOR and execute-in-place

NOR byte access and executable mappings are separate, optional device contracts.
The `cnor_flash_nor` target exposes a bounded read-only array, without assuming
a bus, block device, filesystem, erase geometry or executable address.
The `cnor_xip` target resolves aligned nonempty code extents inside an already
established, trusted, stable read-only executable mapping. It does not infer
executability from a data pointer, authenticate code, relocate code or invoke it.
Both targets independently depend only on `cnor_types`.

The external `cnor_flash_nor_mapped` adapter performs volatile byte reads from
an already mapped NOR read-array window. It does not probe CFI, alter chip mode,
program or erase. The board owns the mapping and its lifetime. No raw flash
write operation or physical-device action is introduced.

An independent ARM926 Versatile/PB profile selects the QEMU CFI flash mapped
at 0x34000000–0x37ffffff. The linker places .text and .rodata in NOR, and .data
and .bss in RAM. The startup initializes only RAM and calls the existing
portable kernel entry and one module. The build generates two synthetic 64 MiB
flash images; the negative control replaces only a separate four-byte NOR fixture.
QEMU attaches each image as read-only pflash and sets the reset PC directly
with its generic loader. It never loads an ELF or copies executable bytes
into RAM. The smoke seeds the data and BSS sentinels in RAM before entry,
requires real code execution and normal module startup/shutdown, checks the
kernel entry address in the QEMU instruction trace, and compares SHA-256
of both NOR images before and after the run. The altered fixture fails
before kernel entry.

Reference command:

```sh
cmake -S . -B build-arm-xip -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake \
    -DCNOR_BUILD_ARM_VERSATILE_XIP=ON -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-arm-xip --target cnor_arm_versatile_xip_smoke
```

Local QEMU 10.0.13 Release and Debug passed: entry instructions observed at
0x340005a0 and 0x34000840 respectively; both images unchanged in both builds.
The ELF RX segment is in NOR and its RW segment is in RAM with NOR load
address for initialized data. No unresolved symbols. The existing RAM-loaded ARM smoke also passed.
All 11 new focused tests passed with ASan and UBSan. All 490 hosted tests,
Doxygen and clang-format passed. Standalone selection built only NOR and
XIP archives without standard headers; the default minimal core retained
its six original archives.

This is a minimal kernel-entry and module-lifecycle XIP proof, not a complete
XIP port of every kernel subsystem. The DB2010/W810i flash map, CFI command
state, protection, cache interaction, and any signed XIP module loading
require their own later experiments. No physical flash was used or written.
