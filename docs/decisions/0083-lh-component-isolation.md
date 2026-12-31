# 0083 — Physically independent LH components

LH now has fifteen components beneath `libs/lh/components/`. Each owns
its public `include/lh/` tree and, where needed, matching implementation
and test directories. All CMake components can be configured directly.
They import only their declared dependencies through shared build
conventions; the root composes them without owning source lists. Meson
uses the same isolated directories and targets. Its private dependencies
contribute link requirements without exporting their include paths.

The primitive type and ABI contracts remain one header-only component,
`lh_types`. Console writer, pixel format, Unicode scalar and ELF32
layout are additional header-only interface targets. Implemented parts
own separate archives. The previous all-header target `lh_headers` is
removed: consumers link the actual contract, and core descriptor users
receive the pixel format contract without the pixel implementation.

Public include names, identifiers and C code do not change. All 57 moved
C/header files retain their exact Git blob IDs; all 734 production and
test C/header/assembly blobs in LH and CNOR match the previous revision.
All 29 public LH header paths are preserved after the logical include
root. Organizational namespace markers describe only packaging before
the logical LH namespace; semantic names remain unchanged.

From an extracted copy of LH, configure
`cmake -S components/memory/view -B build-view`. Building the component
produces only the memory-view and arithmetic archives and runs three
local tests. The external consumer probe confirms math users cannot
include the unrelated ELF32 header, and memory-view users cannot include
its private math implementation contract. Meson independently rejects
both prohibited includes as well.

Verification: all fifteen independent CMake configurations build, and
existing component tests pass. The full standalone library passes 59/59
tests under CMake and Meson. Integrated CNOR passes 490/490 CTest and
456/456 Meson tests. Freestanding LH without standard include paths,
Doxygen, formatting and 114 namespace markers pass. Real x86 and ARM
QEMU boot, signed VFS/FAT32 module smoke, and ARM NOR XIP positive and
negative cases pass; both NOR images remain unchanged. The DB2010
signed kernel and card images build; physical phone execution is not
claimed. CI repeats the direct memory-view and negative include probes.
