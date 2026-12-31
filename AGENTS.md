# CNOR — project rules

Read before changing the project. These are design constraints, not just style.

## Architecture

- CNOR is a modular C11 kernel, not a monolithic bundle of services.
- First isolate complete CMake projects under `components/`. Each project owns
  its CMake entry point, public headers, implementation and focused tests.
  It can be configured directly and may import only declared dependencies.
- Independent libraries live under `libs/`. The current `libs/lh/` is
  derived from CNOR’s former foundation and is a standalone project with
  its own build files, source, headers and tests. It must not depend on CNOR
  files, targets, options, or headers; a consumer may pass compiler options
  through its own documented build input.
- The `external/lh` submodule pins the original C11 LH. It will replace
  `libs/lh/`, which stays strict C99 and receives no new mechanisms.
  Never edit the submodule from CNOR; change LH in its own repository and move
  the pinned commit. `CNOR_BUILD_LH_SUBMODULE` builds it without its OS layer.
  Until the migration, no CNOR project may include its headers: both libraries
  define names such as `lh_bool_t` differently.
- LH composes its own components under `libs/lh/components/`. Each has
  an independent CMake entry point, its own `include/lh/` tree and only
  the required source and test directories. Public paths and symbols are
  independent of the packaging path before the logical `lh` namespace.
  Link the exact target that owns an API; never export the entire LH
  include tree. Header-only contracts do not create empty libraries.
- Within each project, a folder is an isolation boundary and a namespace.
  Preserve small independently selectable library targets.
- Keep build and test orchestration in CMake. Do not introduce Python scripts
  or a Python runtime requirement. Smoke tests are explicit optional targets.
- The root build file composes selected projects with `CNOR_PROJECTS`; it
  does not own individual source files or test cases. Keep each part's build
  definition next to its implementation. Do not add blanket include paths
  from other projects or link unrelated libraries to obtain headers.
- Keep alternative build entry points and their global options at the root.
  Meson composes the same internal projects under `components/` and uses
  its real standalone library subproject under `libs/`. Keep its use optional.
- Dependency direction: LH knows no other project; core and fs use
  LH independently. Dev may use core, runtime may use dev and
  core. Sys owns optional bridges between fs and the kernel or runtime.
  Platform is the external hardware and boot composition, not a dependency
  of any portable project. Keep the public `cnor/...` include names stable.
- Keep external boot adapters separate from internal hardware adapters.
  Contracts are owned by the independent mechanisms, not by an architecture,
  board, bootloader or operating system.
- There is no mandatory FS, UI, network or graphics subsystem. Modules must
  remain replaceable; an absent optional module is a normal situation.
- Extract genuinely shared byte, string and arithmetic mechanisms into
  LH. Link only the needed targets. Preserve caller-side extent,
  ownership and protocol checks; do not use ordinary memory helpers for
  volatile device access or cryptographic erasure.
- Native bitwise arithmetic belongs to the standalone header-only
  `lh_math_bit` component, with the exact `lh/math/bit.h` contract.
  It preserves C99 promotions and evaluates each operand once.
  Extended word-width-aware operations belong to `lh_bit` and consume
  those primitives privately; math/bit must not depend on bit or type.
  Unaligned integer encoding in explicit byte order is the separate
  `lh_bit_endian` under `components/core/bit/endian`; it does not use `lh_bit`.
  Keep hardware register masks and protocol meanings in their own contracts.
  The independent `lh_math_pow2` predicate owns positive power-of-two checks
  for native size and fixed-width words; consumers declare it privately.
  It also owns their exact binary shifts. The independent `lh_math_align`
  owns alignment tests, offsets and rounding in both directions. Interval
  validation, checked addition and checked multiplication are the separate
  `lh_math_range`, `lh_math_add` and `lh_math_multiply`. There is no
  combined math library or header; link each needed component.
- Terminated byte strings belong to `lh_str` under `components/str`. The UTF
  codecs and scalar limits are the separate `lh_str_utf8`, `lh_str_utf16` and
  `lh_str_unicode` components below it. Link only those that are used.
- Pixel encodings belong to the LH drawing namespace: `lh_draw_pixel` and
  `lh_draw_pixel_format` under `components/draw/pixel`. Link only these
  components for framebuffers and displays; there is no combined draw target.
- LH holds data and arithmetic mechanisms only. Executable formats, output
  providers and other operating-system concerns belong to CNOR: core owns
  the ELF32 reader (`cnor/elf32.h`) and the diagnostic writer contract
  (`cnor/console/writer.h`). Do not move them back to LH.
- Keep UTF encodings independent of filesystem names and UI policy. Bounded
  views borrow caller-owned storage; they cannot validate arbitrary addresses.
- Keep platform calls out of portable mechanisms. Use C11; architecture-specific
  assembly belongs at a hardware boundary. No hosted libc requirement in the
  portable core.
- LH owns the shared primitive types. Production code in LH,
  core, fs, dev, runtime, sys and native platform code must not include
  standard library headers. Only hosted tests/tools and the optional external
  cryptography implementation may retain their standard-header dependency;
  the CNOR-facing verifier contract uses LH types. Include the individual
  `lh/numeric/fixed/types.h`, `lh/size/types.h`, `lh/addr/types.h` or
  other required type headers, not a types umbrella. Each primitive family
  owns a separate `limits.h`; include it directly when using its constants.
  A type header validates its own ABI with the corresponding limits. A
  limits header must not import type declarations. Keep compiler ABI
  mapping in its dedicated `lh/compiler.h` and `lh/compiler/` adapter.
  The independent header-only `lh_compiler` under `components/core/compiler`
  owns the ABI adapter and `lh/compiler/attribute/`; sized primitives
  declare it as a dependency.
  Every primitive is its own component under the transparent
  `components/core` folder: `lh_bool`, `lh_null`, `lh_config`, `lh_type`,
  `lh_size`, `lh_numeric_fixed`, `lh_addr`, `lh_bit` and
  `lh_bit_endian`. All but the two bit components
  are header-only. Link those whose headers are used; there is no combined
  primitive target. The independent `lh_type` owns `lh/type.h` and generic
  type properties. It consumes only compiler facts, never primitive typedefs,
  math or bit algorithms; sized primitives depend on it.
  This layer describes compiler syntax without imposing project policy or
  assuming a hosted runtime. Any future project attribute layer may choose
  guarded defaults from those native contracts; the compiler layer must
  never depend on that policy.
  Keep the simple `lh/bool.h` and `lh/null.h` contracts at the LH root; do not
  redefine standard C names. Migrate other projects separately, preserving
  source and binary calling contracts. Hosted tests may use standard headers
  as independent ABI references.
- Pass native object-pointer width through the LH build option
  `LH_POINTER_BITS` (0 is automatic). `lh_addr` checks the requested width
  against `sizeof(void *)` in the actual target compilation; it never
  fabricates a pointer type. Core receives the validated interface.
  Native 32-bit profiles must set 32 and reject conflicting values.

## Names and files

- Use lowercase snake_case for C variables, functions, struct and enum tags,
  and typedefs. Public symbols start with `cnor_` inside CNOR and `lh_` inside LH; names follow the part's
  path, not an arbitrary global namespace. Macro constants use uppercase
  snake_case; type aliases end in `_t`.
- Use lowercase, preferably single-word directory names. Represent hierarchy
  through directories, not flattened folder names joined by underscores.
- Prefer established, unambiguous systems abbreviations such as `addr`,
  `dev`, `sys`, `irq`, `fs`, `ipc`, `mmu` and `bool`. Use the same abbreviation in
  the logical directory, module and corresponding identifier namespace.
  Use the full word if no common abbreviation is clear; do not invent
  opaque contractions. Preserve established ABI names unless a migration
  has been agreed.
- Every semantic directory below a project contributes an ordered namespace
  segment to the public C symbol prefix and the module/library name. The
  logical root namespace is `cnor` for CNOR, including adapters, and `lh`
  for LH. The independently owned library root must not be excluded. Do not duplicate
  a final source/header stem if it already names the containing mechanism.
  For example, `src/cnor/dev/flash/nor/nor.c` owns `cnor_dev_flash_nor_*` symbols.
- A CNOR component identity is a semantic namespace segment. The migrated
  filesystem component owns `cnor/fs/...`, `cnor_fs_*` and `CNOR_FS_*`;
  its root filesystem interface remains `cnor/fs.h` and `cnor_fs_t`.
  Do not repeat the component prefix for that root contract. Public
  adapter headers belong to the same component include tree; the
  implementation remains behind its independent adapter target. Keep
  established serialized and service identifiers unchanged unless
  explicitly migrating the protocol.
- The device component is named `dev` and owns `cnor/dev/...`,
  `cnor_dev_*` and `CNOR_DEV_*`. Its root descriptor is `cnor/dev.h`
  and `cnor_dev_t`. Device catalogs and hardware adapters owned by other
  components are not part of this namespace merely because they use it.
- The optional system bridges belong to the `sys` component. Its
  contracts live in `cnor/sys/...` and its targets and identifiers use
  `cnor_sys_*` / `CNOR_SYS_*`. It consumes other components' contracts
  without re-owning or renaming them.
- A directory used only for organization, packaging, discovery or build
  layout must contain a zero-byte `.namespace-ignore` marker. Ignore exactly
  that directory's name when deriving the namespace, not its children.
  A marker never changes includes, targets, dependencies or symbol names;
  it is a visible architectural convention. Keep corresponding markers in
  mirrored include/source/test paths where that organizational directory exists.
  An unmarked directory always contributes its name. In LH the unmarked
  component path must equal the namespace below `include/lh`, `src/lh` and
  `tests/src/lh`: `components/core/bit` owns `lh/bit.h` and `lh_bit_*`.
  Only `components/core` is transparent: `components/core/bool` owns
  `lh/bool.h`, and the word core never appears in an LH name.
  The namespace check enforces this correspondence.
- Do not mark a semantic or mixed-use directory merely to hide an existing
  naming mismatch. Preserve established public contracts and record such
  exceptions for a separate, explicit compatibility migration.
- Declare a named structure or enum first, followed immediately by its typedef:
  `struct cnor_example { ... };` then
  `typedef struct cnor_example cnor_example_t;`.
- One header / source pair is one independently useful entity or mechanism.
  Data-only types have headers, not empty source files. Keep callbacks,
  descriptors and auxiliary types in their own small headers and subfolders.
  Include exactly the headers needed; no global types umbrella or all-in-one
  include.
- Keep implementation paths aligned with their public headers under
  each CNOR project’s `src/cnor/` and `include/cnor/`, or each LH component’s
  `src/lh/` and `include/lh/`. A root API header may compose only the
  entities required by its own contract.
- Reuse small mechanisms rather than duplicating their implementation.
  Do not introduce needless wrappers, macros that generate functions, or
  gratuitous static inline functions. Ordinary C is preferred.

## History and verification

- Preserve decisions in numbered Markdown documents under `docs/decisions/`. Explain
  what changed, why, boundaries, and measured or tested results.
- Use plain C11 hosted test programs and CTest; do not require C++ or
  external unit-test frameworks.
- Every independent mechanism should have focused tests. Test build and
  compositions too; do not describe host tests as hardware boot tests.
- Work in small reviewable commits in the agreed branch. No AI attribution.
  Do not mix unrelated UI or other experimental work into the main kernel.
- The independent library `libs/lh/` is the portable slice developed within
  CNOR. Its interfaces and sources are owned by that library, not the kernel.

## API documentation

- Documenting source contracts is mandatory; generating API documentation is
  optional. Keep Doxygen configuration and its independent build target under
  `docs/`. Default builds must not discover or require Doxygen. Enable
  `CNOR_BUILD_DOCS` explicitly and invoke `cnor_docs` to validate documentation.
- Every C header and implementation begins with a multiline Doxygen
  block containing `@file`, `@brief` and meaningful details when needed.
- Use only multiline `/** ... */` documentation blocks; no mixed one-line
  documentation, implicit briefs or undocumented public entities.
- Every function and callback has an explicit `@brief`, each actual
  parameter has `@param[in]`, `@param[out]` or `@param[in,out]`, and
  each non-void result has `@return` or explicit `@retval`.
- Describe ownership, lifetime, nullability, preconditions, units and
  failure cases where applicable. A field, enum value, constant or
  typedef also receives an explicit brief; declarations and definitions
  share one authoritative API description in the declaration header.
- Every documented typedef has an explicit `@typedef` with its exact
  declaration, and every documented macro has `@def` with its exact name
  (and parameters for function-like macros). Keep `@brief` in the same
  block. `@define` is not a Doxygen command; do not use it. Header guard
  macros are not API constants. Keep tags consistent with the declaration
  and validate the generated documentation.
- Do not use blanket boilerplate to silence warnings. Run Doxygen with
  missing documentation and parameter warnings enabled and warnings as
  errors. A new public contract is not done until its docs and tests pass.


## C11 and named constants

- The portable core uses strict ISO C11. No GNU-only extensions, compiler
  pragmas, or `#pragma once`. Native target compositions, user programs
  and native module fixtures compile with standard include paths disabled.
  Hosted tools remain separate from native target code.
  Platform-specific extensions belong exclusively in an adapter.
- Use traditional `#ifndef` / `#define` / `#endif` header guards.
  Leave exactly one empty line after the matching guard `#define`, before
  the first include, declaration or comment. Do not separate the two guard
  directives.
- Leave one empty line before each closing preprocessor `#endif` for header
  guards and substantive or nested conditional blocks. A short guard
  containing only one matching, single-line object-like macro definition
  (`#ifndef NAME`, `#define NAME value`, `#endif`) is compact: no empty
  line before its closing directive. Function-like macros, multiline
  definitions and other conditional bodies retain the empty line.
  Always append a C block comment identifying the matching opening condition, for example
  `#endif /* CNOR_IRQ_H */`. Use the macro name for `#ifdef` and `#ifndef`,
  the expression for simple `#if` directives, or a concise, unambiguous
  description for multiline expressions. Never leave a bare `#endif`.
- No unexplained numeric literals. Scalar domain constants are named
  preprocessor macros, not `const` objects. Every constant macro is
  individually protected with `#ifndef NAME` before its definition.
  Enumerations declare named alternatives; their values are not opaque magic
  numbers at use sites. Structural zero, boolean true/false, and explicit test
  fixture values are not unexplained domain constants.
- The const qualifier for read-only access to data through a pointer is
  distinct from defining a numeric constant. Preserve it where it is part
  of a read-only contract; never use const objects as compile-time constants.
- Document the meaning and units of every defined constant using Doxygen.

## Configuration and fallbacks

- `libs/lh/components/core/config/include/lh/config.h` contains only truly shared compile-time settings,
  their named defaults and compatibility checks. It is not a broad include.
- Defaults are guarded with `#ifndef`; explicit build settings take precedence.
  Validate incompatible values where the full configuration is visible. A
  fallback must specify what it guarantees; unknown is not supported.
- A subsystem's constants, contract versions and optional slots stay with
  that subsystem. A build option selects a component, not a second portable
  implementation. Avoid adding settings without a concrete use.

## Formatting and readable Doxygen

- Use the repository's `.clang-format` with clang-format 19.1.7.
  Allman braces, four spaces, no tabs, 100-column code width.
- Place the return type on its own line above the function name and signature;
  keep declarations and definitions consistent. No compressed one-line bodies.
- For Doxygen, write complete thoughts. Break after a sentence, a comma or
  another natural clause boundary, never leave a dangling article, preposition
  or a single unrelated word at the end of a line merely to meet column width.
  Prefer rewriting a phrase or moving the whole phrase to the next line.
  A slight overrun in a documentation line is better than stilted prose.
  `ReflowComments: false` keeps formatting from changing this layout.
- Inspect documentation and the formatted diff by hand. Run the formatting
  check, Doxygen and tests before committing changes.
