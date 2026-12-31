# 0075 — Name the internal project collection components

The former foundation was subsequently extracted as the independent LH
library; see [Decision 0077](0077-independent-lh.md).

The temporary Meson dependency-directory override was subsequently removed;
see [Decision 0076](0076-meson-default-dependency-directory.md).

The seven independently configurable CNOR projects now live in
`components/`. A component can own implementation libraries, public
contracts, hosted tests, or native executable compositions. This name
does not confuse those projects with loadable kernel modules or reserve
a build-system-specific term for the source layout.

Both root build entry points compose the same directories. Meson continues
to reserve `external/` for future wrap dependencies; no wrap is required.
The CMake helper's internal path variable is now `CNOR_COMPONENTS`.
The root selection option `CNOR_PROJECTS`, public include paths, library
target names, module formats and dependency graph are unchanged.
All 53 namespace markers move with their directories, including the
organizational marker at `components/.namespace-ignore`.

Update active build, CI, format, documentation and namespace-check paths.
The earlier numbered decisions record their historical paths; the current
README and AGENTS describe the new layout. Standalone consumers should
point at `components/<project>`, and existing build directories should
be recreated. The W810i repository and its pinned CNOR revision are not
changed by this rename.

Verification: all 490 CTest and 456 Meson tests passed. Each of the seven
standalone CMake projects passed its own tests; the six portable projects
built together with standard headers disabled. Doxygen, clang-format
and all 53 namespace markers passed. Native x86, ARM Versatile and
Versatile NOR XIP smoke tests passed; the x86 VFS and signed module
composition also passed. Both synthetic NOR image hashes were unchanged.
No C or assembly implementation, header, or public API was modified.
