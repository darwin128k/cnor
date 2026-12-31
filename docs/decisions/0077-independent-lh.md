# 0077 — Extract an independent LH library from CNOR

The former foundation project becomes `libs/lh/`. This is a new library
derived solely from the current CNOR implementation, not a dependency on
the existing Legacy Helper repository. It is ordinary tracked source for
now, not a Git submodule. CNOR's six components remain in `components/`.

LH owns its headers under `lh/`, its `lh_*` symbols, primitive types,
compiler ABI adapter, and independently selectable targets. CNOR imports
only the needed LH targets. There is no reverse dependency. CMake takes
explicit library compiler options from the consumer, while short native
smoke builds keep the same six-archive minimal composition. Meson uses
`libs/` as its subproject directory because LH is now a real independent
Meson project with its own entry point, rather than a workaround for
CNOR's internal component directories. No dependency is downloaded.

Migrate the former foundation headers, functions, types, guards, macros
and library targets to the LH namespace. This changes their source and
link names, but leaves data layouts, values, function behavior, machine
calling conventions and CNOR module formats unchanged. For example,
`cnor/types/numeric.h` becomes `lh/types/numeric.h`, and
`cnor_uint32_t` becomes `lh_uint32_t`. Select LH with
`CNOR_PROJECTS=lh` or `cnor_projects=lh`. A separate hosted fixture
target provides synthetic ELF bytes to both LH and CNOR tests without
adding a production dependency. The existing CNOR component prefixes
remain unchanged for a separate, deliberate namespace migration.

Verify independence by copying the library directory outside the
repository and building it there, rather than relying on the original
source tree. All 59 LH tests passed independently under both CMake and
Meson; its freestanding no-standard-header CMake build also passed.
The aggregate 490 CTest and 456 Meson cases passed. All six remaining
components passed their own standalone tests. The portable aggregate
no-standard-header build, format, Doxygen and 53 namespace markers passed.
A deliberately inserted CNOR namespace reference in LH was rejected.
The source-token comparison across 728 original C, header and assembly
files found no change beyond the intended name, include and diagnostic
migration after normalizing formatting.

The x86 and ARM Versatile native smoke and FAT32/VFS/signed-module smoke
passed. NOR XIP executed the portable kernel from the read-only array and
rejected the altered image before entry; both hashes were unchanged. The
DB2010 signed ELF and synthetic card image were built; the DB2010 emulator
and physical hardware were not exercised in this step. No physical flash
was written, and W810i's pinned revision was not moved.

CMake 3.10, strict ISO C99 and the existing modular architecture remain
the reference. The independent library can be extracted to its own
repository later without borrowing CNOR build files.
