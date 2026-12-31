# 0089 — System becomes sys

Rename the optional integration component and build selector from
`system` to `sys`. Its file-backed device catalog, module image,
process loader and user file bridges now own `cnor/sys/...` headers,
`cnor_sys_*` symbols and targets, and `CNOR_SYS_*` constants.
Device-related bridge paths use the agreed `dev` abbreviation. No
umbrella header or extra aggregate library is introduced.

The core process and memory contracts, runtime loader and catalog,
filesystem provider and dev driver contracts remain owned by their
existing components. Service identities, signed envelope fields,
syscall numbers, structure layouts and implementation logic remain
unchanged. All current consumers now include the exact bridge contract
instead of the old path. The root sys namespace-ignore marker is
removed, bringing the checked count to 108. The namespace checker
requires every sys public header to be beneath the logical
`cnor/sys/` path and rejects the old bridge prefix families.
Both agent rule files already record the agreed `sys` abbreviation.

Comparison of all 735 original C/header/assembly files with the dev
migration as the parent verifies the exact 63 identifier mappings and
include path substitutions. Only 29 files are affected; no other tokens
change apart from formatting whitespace and line continuations.
All ten exported symbols in six sys archives use the component prefix,
and all eleven sys public headers belong to that namespace.

Verification: 490/490 integrated CTest and 456/456 Meson cases,
69/69 standalone sys and 34/34 standalone platform, and sys without
standard include paths. Doxygen, formatting and 108 namespace markers
pass. Real x86 and ARM VFS/FAT32 and unsigned dynamic module boot and
the NOR XIP positive and negative checks pass. No external
cryptography was downloaded, and no physical flash was accessed.
