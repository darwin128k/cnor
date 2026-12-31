# 0072 — Explicit organizational namespace exclusions

The internal project directory was subsequently renamed to `components/`;
see [Decision 0075](0075-components-layout.md). The paths below record this decision at the time.

A semantic directory contributes its name to the module/library and public C
symbol namespace in order. The root is `cnor`. A directory which only organizes
the project is explicitly marked with a zero-byte `.namespace-ignore` file.
The marker excludes just the current directory name, never the subtree.
It is a convention, not a CMake or compiler switch.

Examples:

| Source location (relative to subprojects) | Module / public prefix |
| --- | --- |
| `device/src/cnor/flash/nor/nor.c` | `cnor_flash_nor` |
| `platform/adapters/hardware/flash/nor/mapped/mapped.c` | `cnor_flash_nor_mapped` |
| `fs/adapters/storage/gpt/gpt.c` | `cnor_gpt` |
| `core/src/cnor/memory/physical/physical.c` | `cnor_memory_physical` |

53 organizational directories now have markers: the project collection and
project roots, CMake/source/include/test groupings, adapter/target groupings,
storage/description/hardware/boot/crypto groupings where those names do not
form part of the corresponding public namespace. Real semantic directories
such as `memory`, `flash`, `nor`, `xip`, `module` and `cnor` are not excluded.

Existing public names remain unchanged. Some semantic directories contain
mixed historical patterns, e.g. `core/.../time` has `cnor_time_source` and
`cnor_deadline`, `scheduler` has `cnor_scheduler` and `cnor_quantum`,
`device` contains `cnor_resource`, and the hardware architecture folders
contain both architecture-prefixed and controller-prefixed names. These are
not silently marked as organizational; any renaming of established public
contracts must be separately reviewed.

The root AGENTS.md defines the convention. The independent namespace check
verifies required markers and zero length, and runs in CI alongside formatting.
No headers, implementations, includes, library names or build dependency
relations were changed.
