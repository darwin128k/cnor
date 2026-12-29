# 0033 — Optional flattened Device Tree adapter

## Decision

Device Tree is one source of hardware description, not a kernel dependency.
The same native SP804 driver and the same portable device and service
contracts accept either static Versatile/PB board data or the normalized
description read from a real compiled DTB.

```text
   board.dts --- dtc ---> board.dtb --- bounded FDT reader
                                                |
                                  Versatile normalization
                                                |
   static C board data -----------------> cnor_device_t
                                                |
                                      same driver binding
                                                |
                                  service tree / time source
```

The optional reader implements version 17 (compatible version 16) with
header/block bounds, aligned tokens, bounded NUL strings, the reservation
map terminator, full root/child/end structure validation, zero padding and
a bounded nesting depth. It decodes big-endian cells without native casts.
Queries operate on direct children and properties; duplicate matching
names are rejected instead of selected arbitrarily. All bytes remain
borrowed and immutable. No hosted library or dynamic allocation is required.

See the [Devicetree Specification, format](https://devicetree-specification.readthedocs.io/en/stable/flattened-format.html)
and [device tree basics](https://devicetree-specification.readthedocs.io/en/stable/devicetree-basics.html).

## Initial board binding

The board-authored DTS uses one address cell and one size cell at the root,
direct physical register ranges, explicit enabled status, a PL190 interrupt
controller with a single interrupt cell, and a direct SP804 input frequency.
The board adapter selects the known timer and controller nodes, compares
the explicit interrupt-parent phandle to the controller's phandle, and
translates that controller to the existing board IRQ domain. It copies
normalized resource values into caller-owned storage and borrows
compatibility strings from the immutable DTB.

This is deliberately a small CNOR board fixture, not a full implementation
of Linux's SP804 clock bindings. It rejects unsupported cell layouts,
explicit alternate interrupt and clock descriptions, missing/malformed
required properties and disabled nodes. The existing native driver still
checks address, length, IRQ and frequency limits. The description is
board-authored and trusted as hardware topology: structural parsing alone
does not authorize MMIO or prove that real hardware exists.

General phandle indexing, inherited interrupt-parent, multi-cell and bus
address translation, clock provider graphs, memory reservation semantics,
PCI/ACPI, overlays and dynamic enumeration are future work.

## Reproducing the two ARM builds

The normal build still uses static C board data and has no dtc dependency.
For the optional DTS path, install a host device-tree compiler and configure:

```sh
cmake -S . -B build-arm-dtb \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake \
  -DCNOR_BUILD_ARM_VERSATILE=ON -DBUILD_TESTING=OFF \
  -DCNOR_VERSATILE_USE_DTB=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-arm-dtb --target cnor_arm_smoke
```

CMake invokes dtc and embeds the resulting original bytes without replacing
them with generated C resource tables. This is a linked firmware-free
fixture, not yet a DTB handed over at boot by a bootloader. The smoke check
requires the distinct `CNOR ARM: DTB timer binding OK` marker in DTB mode,
then the same native time service and process/runtime probes. CI's existing
ARM job now builds both routes.

## Verification

203/203 hosted tests pass (10 new), including all truncated fixture prefixes,
every single-byte XOR mutation, malformed headers, reservation framing,
tokens and property extents, duplicate queried properties, invalid strings,
wrong interrupt-parent, disabled timer, unsupported cell layout and
normalized resource values. A changed input-frequency cell is reflected
in the normalized description; values are not hard-coded by the adapter.
AddressSanitizer and UndefinedBehaviorSanitizer pass the mutation and
truncation tests. The hosted fixture is the compiled board-authored DTS;
hosted tests do not require dtc. Formatting and strict Doxygen generation
pass. Core-only builds omit the FDT reader. x86 regression boots and the
DB2010 image builds; the custom DB2010 emulator was not rebuilt in this
workspace for this milestone.

Final DTB configuration: five Release boots and one Debug boot, plus the
static ARM and x86 regression boots; no unresolved ARM symbols.
