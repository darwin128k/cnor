# 0087 — FS owns its namespace

The file-system component is the first CNOR component whose identity
participates in the logical namespace. Its provider root remains
`cnor/fs.h` and `cnor_fs_t`; subordinate contracts have
`cnor/fs/...` include paths, `cnor_fs_*` C identifiers and
`CNOR_FS_*` constants. Its fourteen archives and test executables
use matching prefixes, and the FS test cases start with `fs.`.

Block, VFS and each storage adapter now publish their headers below
the FS component's own include root. The adapter implementations and
tests stay separate, but the redundant `storage` grouping inside
the FS component is removed. No adapter exports the entire project
source tree as an include directory. Existing filesystem capability
strings (including `cnor.block`), data formats, values, function
signatures and structure layouts remain unchanged. The provider root
is not renamed to a doubled `cnor_fs_fs`. No compatibility forwarding
headers, duplicate targets or aliases are added.

Remove the FS root ignore marker and the three redundant storage
layout markers; the checked count becomes 110. The namespace checker
rejects the old FS prefix families, headers escaping `cnor/fs/` and
the ignored FS root. Other components' namespace decisions are unchanged.

Verification: all 735 original C/header/assembly files compared against
the exact 505 identifier mappings and path mappings; the 114 affected
files differ only by those substitutions and formatting whitespace or
macro line continuations. All 63 exported symbols across 14 FS archives
are unique and have the `cnor_fs_` prefix; all 60 headers are under
the logical FS include namespace. No LH source or build file changed.

490/490 integrated CTest and 456/456 Meson cases passed. Direct FS builds
pass 116/116 tests including both independently created FAT images;
standalone system and platform pass 69/69 and 34/34. FS also builds
without standard include paths. Doxygen, formatting and 110 markers
pass. Real x86 and ARM926 VFS/FAT32 load, user file ABI and dynamic
module smoke tests pass. DB2010 kernel and card images build; physical
phone execution is not claimed. ARM NOR XIP positive and negative
checks pass with both synthetic images unchanged. The local signed-module
smoke was not run because the external dependency checkout was blocked;
the existing CI workflow remains unchanged apart from target names.
