# 0067 — An alternative Meson build of the portable projects

The original entry-point location was superseded by
[Decision 0074](0074-root-meson.md). The verification below records the original build.

## Decision

The portable CNOR projects can now also be configured, built and tested with
Meson. CMake stays the reference build: every project still owns its CMake
entry point, the root `CMakeLists.txt` still composes the selected projects
through `CNOR_PROJECTS`, and no CMake file was changed for this decision.

The Meson build adds these files and nothing else:

- `subprojects/meson.build` — the composition entry point;
- `subprojects/meson_options.txt` — the single option, `cnor_projects`;
- `subprojects/<project>/meson.build` for foundation, core, fs, device, runtime
  and system — one file per project, next to the CMake entry point it mirrors.

Each project file declares the same library targets, the same hosted test
programs and the same test cases as its `CMakeLists.txt`, in the dependency
order of that file. The Meson targets are ordered topologically, because Meson
evaluates a variable where it is assigned, unlike CMake.

### Why the entry point lives in `subprojects/`

Meson reserves the directory name `subprojects/` for wrapped dependencies. A
source root that contains such a directory cannot enter the projects inside it
and reports a sandbox violation. The composition file is therefore placed in
`subprojects/` itself and configured from there:

```
meson setup <build dir> subprojects
meson compile -C <build dir>
meson test -C <build dir>
```

### Selection

`cnor_projects` is a comma-separated list, with the same project names the
CMake build uses, and it defaults to `foundation,core,fs,device,runtime,system`.
Whitespace around a name is ignored and a repeated name is collapsed. The
composition file

- rejects an unknown project name;
- rejects an empty selection;
- rejects a project whose declared imports are not selected, for example
  `core` without `foundation`, instead of failing later with an undefined
  variable;
- enters the selected projects in the canonical dependency order, so the order
  in which the user lists them does not matter.

### Compiler arguments and checks

The portable sources are compiled as strict ISO C99 with `-ffreestanding` and
with warnings as errors. The arguments are taken from
`meson.get_compiler('c').get_supported_arguments(...)`, so a toolchain that
does not know one of them is not asked to use it. The hosted test programs keep
the ordinary warning level of the toolchain and are not compiled as
freestanding.

Foundation keeps its two ABI checks in the Meson build: a probe library is
compiled with `-nostdinc` to prove that the primitive types need no standard
header, and two `compiles()` probes reject an octet type or a signedness that
would silently change the calling contract.

## Boundaries

- The platform project is deliberately absent. It is the external hardware and
  boot composition, not a portable project, and it is not part of this
  alternative build.
- No C source, header or CMake file changed. This decision adds a second way to
  build the same sources and the same tests.
- The Meson build requires no Python script of this repository. The files were
  produced with a one-off generator that is not committed and is not part of
  either build.
- A project file mirrors the CMake targets of its own project and imports only
  the projects its CMake entry point declares. No blanket include path and no
  unrelated link was added.
- Smoke targets, the native x86 Multiboot target and the documentation target
  stay in CMake only.

## Verification

Measured in an Ubuntu 24.04 environment with Meson 1.3.2, GCC 13.3 and Ninja
1.11.1, against the sources of commit `1d70c51`:

- `meson setup` reports 127 build targets; `meson compile` completes all 268
  steps of the default selection.
- `meson test` passes 447 of 447 tests with no failure, no skip and no timeout.
- The test names of the Meson build were compared with the test names of the
  CMake build of the same sources. The sets are identical except for the 32
  tests of the platform project, which the Meson build does not contain, and
  the Meson build adds no test of its own.
- The per-project test counts match the CMake build exactly: foundation 59,
  core 133, fs 114, device 37, runtime 35, system 69.
- A partial selection was built and tested: `cnor_projects=' fs , foundation '`
  passes 173 of 173 tests, which is the sum of the two projects.
- The selection diagnostics were exercised: `core` alone reports that it
  requires `foundation`, and an unknown name is reported as unknown.
- The CMake reference build is unaffected: it still configures and passes 479
  of 479 tests.

The Meson build was not validated with Doxygen, and the documentation target
does not exist in it. The native x86 scenario of decision 0066 stays a CMake
target and was not re-run for this decision.
