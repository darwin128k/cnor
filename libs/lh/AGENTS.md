# LH — standalone library rules

Read before changing the library. This directory is a self-contained,
freestanding C99 library and must remain usable outside its parent repository.

## Architecture and build

- Each small mechanism owns its public contract, implementation, dependencies
  and focused tests. Reuse an existing mechanism rather than cloning it.
- Each component lives under `components/` and owns its distinct
  `include/lh/`, matching `src/lh/` and test directories as needed.
  Header-only contracts use interface targets, not empty source files.
  Public `lh/...` paths are stable and independent of packaging. No
  library may export another component's include directory directly;
  link the exact dependency target instead. Primitive contracts are separate
  components under `components/core`: `lh_bool`, `lh_null`, `lh_type`,
  `lh_config`, `lh_size`, `lh_numeric_fixed`, `lh_addr`, which also owns
  pointer-width configuration, `lh_bit` and `lh_bit_endian`. All but the
  two bit components are header-only. The independent header-only
  `lh_compiler` owns compiler ABI and declaration syntax under
  `components/core/compiler`.
  Sized primitives depend on `lh_compiler`, never the reverse.
- Generic type properties belong to the independently selectable header-only
  `lh_type` under `components/core/type`. It depends only on compiler
  facts such as native byte width, not on primitive typedefs, math or bit
  algorithms. Primitive types may depend on it. Use the exact
  `lh/type.h` contract and the `LH_TYPE_*` namespace.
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
- Pixel encodings belong to `lh_draw_pixel` and `lh_draw_pixel_format` under
  `components/draw/pixel`. Later drawing mechanisms own separate components
  beside them; there is no combined draw target.
- Keep CMake 3.10 and strict ISO C99 as the reference. Meson is optional and
  mirrors the same library targets and tests; no Python scripts, C++ or Google
  Test are needed. Build and test this directory independently.
- No dependency on a parent kernel, board, operating system, hosted libc or
  standard library headers in production code. Hosted tests may use standard
  headers as independent references. Compiler ABI differences belong only in
  the dedicated compiler adapter. Consumers may pass native compiler flags
  through `LH_COMPILE_OPTIONS`; do not infer their environment.
- Keep compiler facts and project policy separate. `lh/compiler/type.h`
  identifies the compiler family; `lh/compiler/attribute/` exposes native
  declaration spellings and portable C equivalents without assuming project
  policy or a hosted runtime. An unsupported extension remains unavailable,
  not silently replaced by a weaker implementation. Project-specific
  attribute defaults, if added later, must be independently guarded and
  depend on the compiler layer, never the reverse.
- `LH_POINTER_BITS` (CMake) and `lh_pointer_bits` (Meson) specify the
  expected object-pointer width in bits, with zero meaning automatic.
  Validate explicit values against the actual compiler ABI with its target
  flags; reject mismatches at configuration and in the pointer-width contract.
  This option is never used to define a different C pointer representation.
- Root CMake and Meson entry points compose components through their
  local `add_subdirectory()` and `subdir()` build definitions. Every
  component can also configure independently with CMake and import only
  its declared dependencies. A module owns its build files,
  source list and dependency targets; its matching test directory owns test
  executables and cases. Never collect module source files in the root build
  or compile a different module's implementation directly. Select a module
  by its library target; its dependencies follow the declared target graph.
- Each mechanism remains independently selectable. Hosted test fixtures are
  never production dependencies. No global umbrella header or blanket
  include dependencies.

## Names and contracts

- Use lowercase snake_case; public identifiers have the `lh_` prefix,
  typedefs end in `_t`, and macro constants use uppercase `LH_` names.
- Prefer established, unambiguous systems abbreviations such as `addr`,
  `dev`, `sys`, `irq`, `fs`, `ipc`, `mmu` and `bool`. Use the same abbreviation in
  the logical directory, module and corresponding identifier namespace.
  Use the full word if no common abbreviation is clear; do not invent
  opaque contractions. Preserve established ABI names unless a migration
  has been agreed.
- Semantic folders contribute ordered namespace segments. A purely
  organizational directory may have an empty `.namespace-ignore`; do not
  use a marker to hide a semantic naming mismatch. A marker excludes exactly
  that directory's name. Mark layout directories (`include`, `src`, `tests`),
  never a component such as `bit` or `math`: its unmarked path must equal
  the namespace below `include/lh`, `src/lh` and `tests/src/lh`.
  Only the `components/core` folder is transparent. It groups primitive
  components such as `core/bool` (`lh/bool.h`) and `core/size`
  (`lh/size/types.h`); the word core never appears in a target or C name.
- Define a named structure or enum first, then its typedef. Separate type
  declarations and limits into `types.h` and `limits.h` where appropriate.
  A limits header can be included alone; its types header retains ABI
  validation. Include the exact contract used, including the limits header
  when consuming its constants.
- Use named, individually guarded constants instead of unexplained numeric
  literals or const objects as compile-time constants. Preserve const
  qualifiers on read-only data access. Check invalid values at compile time.

## Preprocessor and formatting

- Use traditional header guards, not pragma once. Keep the matching opening
  guard directives together, then exactly one empty line before contents.
- A short guard containing only one matching single-line object-like macro
  definition is compact, without an empty line before the closing directive:

  ```c
  #ifndef LH_EXAMPLE_LIMIT
  #    define LH_EXAMPLE_LIMIT 16u
  #endif /* LH_EXAMPLE_LIMIT */
  ```

- Leave one empty line before the closing directive of header guards and
  all substantive, multiline or nested conditional bodies; function-like
  macro blocks also retain the empty line. Every closing `#endif` has a C
  block comment identifying its opening condition.
- Use clang-format 19.1.7, Allman braces, four spaces, no tabs and 100-column
  code width. Put function return types on their own line.
- Use multiline Doxygen blocks throughout: `@file`, `@brief`, each actual
  parameter with direction, and a return or explicit return values for
  non-void results. Document fields, typedefs and constants. Keep descriptions
  meaningful, and break prose at natural clause boundaries, not arbitrarily.

- Every documented typedef has an explicit `@typedef` with its exact
  declaration, and every documented macro has `@def` with its exact name
  (and parameters for function-like macros). Keep `@brief` in the same
  block. `@define` is not a Doxygen command; do not use it. Header guard
  macros are not API constants. Keep tags consistent with the declaration
  and validate the generated documentation.

## Verification

- Test each mechanism using plain C99 and CTest; the optional Meson targets
  must exercise the same cases. Check invalid inputs and independent
  header compilation, including a build without standard include paths.
- Keep library source and binary contracts stable unless the owner approves
  an explicit migration. Record the reason and evidence for changes; run
  formatting, Doxygen validation and the relevant standalone tests.
