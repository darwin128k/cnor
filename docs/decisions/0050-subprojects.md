# 0050 — Independent CMake projects

The former foundation was subsequently extracted as the independent LH
library; see [Decision 0077](0077-independent-lh.md).

The internal project directory was subsequently renamed to `components/`;
see [Decision 0075](0075-components-layout.md). The paths below record this decision at the time.

## Decision

An independent library target inside a single global source and include tree is
not the same as an independent project. Move the existing mechanisms into seven
first-party projects under `subprojects/`. There is no source duplication and
no new Git submodule. The root build is a composition of projects, not the owner
of their individual sources or tests.

```text
foundation
  ^      ^
  |      |
 core    fs
  ^
  |
 device
  ^
  |
 runtime

system -> fs, runtime (optional file-backed bridges)
platform -> selected portable contracts and native adapters
```

Arrows indicate a dependency on a lower-level project. Device also uses
foundation through its declared targets; runtime uses core and device for
the native lifecycle and driver catalog. Core cannot depend on fs. The system
project owns the VFS-backed user file, executable and module loading bridges,
including catalog file loading. These bridges were previously interleaved
with the mechanisms that can operate on bytes alone. The foundation is
independent of every kernel project and holds existing portable text, pixel,
ELF32 and shared configuration contracts; further helper extraction is a
separate change.

Each portable project has its own `CMakeLists.txt`, `include/cnor/`,
`src/cnor/` and tests, with adapters where applicable. Platform owns native
boot/hardware adapters and board compositions. All public header names,
library targets, fixture formats, syscall values and runtime contracts remain
unchanged. The project-local include path replaces the old universal directory;
dependencies supply their own headers through CMake usage requirements.
Independent fixture programs explicitly use only the ABI headers they need.
The shared CMake helper preserves strict C99, CMake 3.10 and native flags;
standalone projects import their declared sibling dependencies without
registering the siblings' tests.

## Build and isolation

```sh
cmake -S subprojects/foundation -B build-foundation
cmake --build build-foundation
ctest --test-dir build-foundation --output-on-failure

cmake -S subprojects/core -B build-core
cmake --build build-core
ctest --test-dir build-core --output-on-failure

cmake -S subprojects/fs -B build-fs
cmake --build build-fs
ctest --test-dir build-fs --output-on-failure

cmake -S . -B build-fs-only -DBUILD_TESTING=OFF -DCNOR_PROJECTS=fs
cmake --build build-fs-only
```

The root `CNOR_PROJECTS` list defaults to the seven projects. A narrowed root
selection configures just that subset and its declared dependencies and builds
the selected projects even when tests are disabled. The original default
headless minimal core build, native smoke target names and build artifact paths
under `build/targets/` remain available. Historical decision records describe
the source paths at their original commits; current paths are below
`subprojects/<project>/`. Doxygen and formatting explicitly visit project-owned
source directories, not generated build trees. CI verifies all seven standalone
builds in addition to the complete suite.

## Verification

- Aggregate hosted suite: 376/376 ordinary cases; 380/380 with independently
  generated FAT16/FAT32 images, real host W^X and RFC 8032 Ed25519 verification.
- Direct standalone builds: foundation 16, core 133, fs 62, device 36,
  runtime 28, system 69, platform 32 tests; all passed. Their sum is 376.
- Explicit root foundation-only, core-only and fs-only builds passed by
  inspection of produced archives. Foundation contained only its three
  helper libraries, core contained no filesystem/runtime/device archive,
  and fs contained no kernel archive.
- Headless x86 and ARM native Release smoke passed. Signed-module plus FAT32
  smoke passed in Release and Debug on both architectures. DB2010 W810i
  card/LCD/keypad/user-service smoke passed in Release and Debug; 6535/7255
  sectors read, zero card writes, unmodified card image, two keypad IRQs and
  all 38720 LCD pixels exact for both. The physical phone is not flashed.
- Doxygen with warnings as errors and clang-format 19.1.7 passed. No C
  implementation or public header was altered, only a fixture include path
  and build/documentation files. CMake 3.10 syntax is retained; the local
  builds ran on the available newer CMake, not Windows XP.
