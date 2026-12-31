# 0088 — Device becomes dev

Rename the project directory and CMake/Meson project selector from
`device` to `dev`. Its root interface is `cnor/dev.h` and
`cnor_dev_t`; all subordinate device-owned public headers are under
`cnor/dev/`, and their C identifiers and build targets use
`cnor_dev_*` / `CNOR_DEV_*`. The user-facing bridges are under
`cnor/dev/user/`. The resource lookup is named
`cnor_dev_find_resource` to distinguish it from the named resource
type. Key identity and action constants belong to the input namespace.

The runtime and system device catalogs and platform hardware adapters
are owned by their respective components; they are not renamed as
though they belonged to dev. All of their uses of dev contracts are
updated. Capability strings, user wire values, return values, calling
contracts and structure layouts remain unchanged. No old directory,
forwarder or duplicate target is kept. The root dev ignore marker is
removed, bringing the checked count to 109. Both AGENTS.md files record
the agreed `dev` and `sys` abbreviations; LH code remains unchanged.

Verification: all 735 original C/header/assembly files compared against
the exact 209 identifier mappings and new include paths; 91 affected
files differ only by these substitutions and formatting whitespace or
macro line continuations. All 19 exported symbols in 11 dev archives
are unique and use the component prefix. All 43 public headers belong
to the dev namespace. 490/490 integrated CTest and 456/456 Meson
cases, 46/46 standalone dev, 35/35 runtime, 69/69 system and 34/34
platform cases pass. Freestanding dev, formatting, Doxygen and 109
namespace markers pass. Real x86 and ARM VFS/FAT32 and unsigned dynamic
module boot, DB2010 kernel/card image builds, and NOR XIP positive and
negative cases pass. Signed smoke was not run locally; no external
cryptography dependency was downloaded in this migration.
