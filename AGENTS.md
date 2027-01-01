# CNOR — project rules

Read before changing the project. These are design constraints, not just style.

## Architecture

- CNOR is a modular C11 kernel, not a monolithic bundle of services.
- First isolate complete CMake projects under `components/`. Each project owns
  its CMake entry point, public headers, implementation and focused tests.
  It can be configured directly and may import only declared dependencies.
- LH is the original C11 library, pinned as the `libs/lh` submodule. Never
  edit it from CNOR: change LH in its own repository, then move the pinned
  commit. LH knows nothing about CNOR. `cnor_require_lh` builds it without its
  operating-system layer, its own tests and optional web, script and
  compression parts. Every consumer links `lh_core`, the foundation of LH, and
  nothing else of it. Only test programs also link `lh_test`.
- Use an LH mechanism where one exists, directly and without a CNOR wrapper.
  A missing general mechanism is added to LH by its own rules, not to CNOR.
  CNOR owns only what belongs to its domain: UTF-16 in `fs` and framebuffer
  pixel sizes in `core`.
- Check an offset and size with `lh_interval_ropen_contains_range_by_size` and
  a sum with `lh_interval_closed_is_add_overflow`. The latter requires a first
  operand inside the interval. `lh_interval_closed_is_mul_overflow` divides, so
  use it only with a constant second factor. For variable factors take the full
  product from `lh_numeric_mul_u64_full`: native targets link no division
  runtime.
- `lh_str_ptr_equals` needs two non-null strings and treats two empty ones as
  equal. Validate names before comparing them.
- Within each project, a folder is an isolation boundary and a namespace.
  Preserve small independently selectable library targets.
- Keep build and test orchestration in CMake. Do not introduce Python scripts
  or a Python runtime requirement. Smoke tests are explicit optional targets.
- The root build file composes selected projects with `CNOR_PROJECTS`; it
  does not own individual source files or test cases. Keep each part's build
  definition next to its implementation. Do not add blanket include paths
  from other projects or link unrelated libraries to obtain headers.
- Keep alternative build entry points and their global options at the root.
  Meson composes the same internal projects under `components/` and builds
  LH through its CMake files. Keep its use optional.
- Dependency direction: LH knows no other project; core and fs use LH
  independently. Dev may use core, runtime may use dev and
  core. Sys owns optional bridges between fs and the kernel or runtime.
  Platform is the external hardware and boot composition, not a dependency
  of any portable project. Keep the public `cnor/...` include names stable.
- Keep external boot adapters separate from internal hardware adapters.
  Contracts are owned by the independent mechanisms, not by an architecture,
  board, bootloader or operating system.
- There is no mandatory FS, UI, network or graphics subsystem. Modules must
  remain replaceable; an absent optional module is a normal situation.
- Preserve caller-side extent, ownership and protocol checks around LH calls;
  do not use ordinary memory helpers for volatile device access or
  cryptographic erasure. LH asserts reject null pointers in Debug builds, so
  check them before the call.
- `lh_addr_align_down` and `lh_addr_align_up` build their mask in the type of
  the alignment. Cast it to the type of the address when that is wider.
- `lh_bool_t` is a byte, not `_Bool`: a conversion keeps the low eight bits.
  Store only comparisons, logical expressions, `lh_bool_true` or
  `lh_bool_false` in it, never a masked wider value.
- Executable formats and output providers belong to CNOR: core owns
  the ELF32 reader (`cnor/elf32.h`) and the diagnostic writer contract
  (`cnor/console/writer.h`).
- Keep UTF encodings independent of filesystem names and UI policy. Bounded
  views borrow caller-owned storage; they cannot validate arbitrary addresses.
- Keep platform calls out of portable mechanisms. Use C11; architecture-specific
  assembly belongs at a hardware boundary. No hosted libc requirement in the
  portable core.
- LH owns the shared primitive types. Production code in CNOR must not include
  standard library headers. Only hosted tests/tools and the optional external
  cryptography implementation may use them; the CNOR-facing verifier contract
  uses LH types. LH itself needs the freestanding compiler headers, such as
  `limits.h`. With GCC and Clang every CNOR part is therefore compiled with
  `-nostdinc` and only those compiler directories.
- Include the individual LH headers, such as `lh/core/numeric/fixed/types.h`,
  `lh/core/size.h`, `lh/core/addr.h`, `lh/core/bool.h` and `lh/core/null.h`.
  Limits have separate headers and must not be used in `#if` expressions,
  because they contain casts.

## Names and files

- Use lowercase snake_case for C variables, functions, struct and enum tags,
  and typedefs. Public symbols start with `cnor_`; names follow the part's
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
  logical root namespace is `cnor`, including adapters. Do not duplicate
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
  An unmarked directory always contributes its name.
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
  each CNOR project’s `src/cnor/` and `include/cnor/`. A root API header may compose only the
  entities required by its own contract.
- Reuse small mechanisms rather than duplicating their implementation.
  Do not introduce needless wrappers, macros that generate functions, or
  gratuitous static inline functions. Ordinary C is preferred.

## History and verification

- Preserve decisions in numbered Markdown documents under `docs/decisions/`. Explain
  what changed, why, boundaries, and measured or tested results.
- Write tests in plain C11 on `lh_test`, the test library of LH, and run them
  with CTest; do not require C++ or external unit-test frameworks. A missing
  check is added to `lh_test`, not to CNOR.
- A test program defines `cnor_test_list` (`cnor/test/list.h`) and is declared
  with `cnor_add_tests`. The names of its cases stand only in that list; CMake
  asks the built program for them. Use `lh_test_check_*` where both values help
  to understand a failure and `lh_test_require` where the case cannot go on.
- CTest runs each case in its own process, Meson all cases of a program in one.
  A case must therefore set every static variable it relies on.
- The same programs also run without an operating system. A build for a board with
  `BUILD_TESTING=ON` makes an image of each and runs it in QEMU. Keep a test free of
  the C library apart from `string.h`; use LH types, because `size_t` and
  `lh_usize_t` differ on 32-bit targets. Declare a test that needs the host only
  when `CNOR_NATIVE_TESTS` is off.
- Give a test program with a large static medium its need as `MEMORY` in MiB. A board
  with less memory lists it as disabled.
- A board joins by providing the target `cnor_test_machine`
  (`cnor/test/machine.h`, `cmake/tests/machine.cmake`). Nothing else may depend on it.
- The test mechanism consists of small parts as well: the output, the end of a run, the
  report of an exception, the run itself and the runner. A board only composes them. Put
  a mechanism that a second board could use in a part of its own, not in a `start.c`.
- Every independent mechanism should have focused tests. Test build and
  compositions too; do not describe host tests as hardware boot tests.
- Work in small reviewable commits in the agreed branch. No AI attribution.
  Do not mix unrelated UI or other experimental work into the main kernel.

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
