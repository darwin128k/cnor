# 0056 — Own freestanding primitive types

## Decision

The portable foundation should own its own type vocabulary and numeric
limits. A genuine compiler ABI remains necessary: for example, on LP64
the C compiler may define a 64-bit integer as long, whereas on LLP64 it
must use a different underlying type. Picking a merely equally sized C
type would break function-pointer and pointer argument compatibility.

```text
foundation: cnor_types (header-only)
    +-- numeric.h   exact-width signed / unsigned integers and limits
    +-- size.h      native object sizes and signed differences
    +-- address.h   signed / unsigned object-pointer representations
    +-- boolean.h  C99 logical type and values
    +-- null.h     C null pointer constant
           |
           +-- compiler.h selects an explicit ABI description
                    +-- compiler/builtin.h
                    +-- compiler/msvc.h
                    +-- build-provided CNOR_TYPES_ABI_HEADER
```

There is no umbrella type header, implementation library, global symbol,
allocation or dependency on core, device, filesystem, platform or libc.
The numeric contract covers 8, 16, 32 and 64-bit signed and unsigned
integers with eight-bit bytes and the corresponding ranges. The native
size and address contracts describe the compiler's native ABI, not a
fixed 32-bit or 64-bit address assumption. C99's `_Bool` preserves scalar
assignment normalization. Floating point is not introduced: the present
kernel primitives do not need an FPU contract.

The compiler adapter selects the predefined integer type/limit macros
when available (as documented by [GCC](https://gcc.gnu.org/onlinedocs/cpp/Common-Predefined-Macros.html)),
or the Microsoft Windows data model. For other C99 compilers,
`CNOR_TYPES_ABI_HEADER` can name a supplied header describing their actual
C ABI using the `CNOR_ABI_*` type and limit macros. An unknown compiler
without a description fails configuration/compilation rather than guessing.
Typedef-array C99 compile-time checks enforce byte width, integer widths,
signedness, representable ranges and native pointer/size widths. Fixed
numeric bounds and logical constants cannot be changed by build overrides.
These checks do not prove ABI identity for every conceivable custom
compiler; the adapter owns that responsibility. The hosted reference test
redeclares the same function prototype using standard and CNOR types,
so merely equal sizes with incompatible underlying C types fail compilation.

MSVC has no C99 language mode. Modern Microsoft C compilers (19.28 and
later) select their C11 mode for the actual C99 `_Bool` keyword, as
described in the [Microsoft C keywords reference](https://learn.microsoft.com/en-us/cpp/c-language/c-keywords).
The source still uses only C99 constructs, CMake retains its 3.10 minimum,
and GCC and Clang still use C99. Older Microsoft compiler modes lacking
C99 semantics are not silently emulated; the intended XP/MinGW experiment
remains unverified.

## Migration boundary

Production foundation headers and sources now use the own primitives
exclusively, including binary encoding, checked math, borrowed views,
text and Unicode, pixel formats, ELF32 and the console writer callback.
The x86 16550 and ARM PL011 callback adapters use the same named types.
All API symbols, function behavior, existing layouts and actual underlying
types stay unchanged. Standard macros and typedef names are not redefined,
so hosted and not-yet-migrated projects may continue using their existing
type headers. Hosted tests use explicit standard includes as an independent
ABI reference rather than relying on transitive includes.

The other subprojects are not yet standard-header-free. Migration proceeds
by independent subproject boundaries, protecting the existing boot and
module contracts. This does not claim removal of compiler internals,
assembly, external optional crypto or hosted test tools.

## Verification

- Five new hosted primitive tests compare integer limits, size/difference,
  object pointer round trips, logical normalization and null values against
  the hosted compiler. The function redeclarations check exact C type
  compatibility. Configuration rejects intentionally wrong octet width
  and unsigned signedness.
- All foundation production libraries compile independently with
  `-nostdinc -ffreestanding`. A separate test compile target includes every
  primitive header while standard include paths are disabled (MSVC /X or
  GCC/Clang -nostdinc). Linux CI now repeats the whole foundation build
  without standard include paths. No hosted library is linked by this proof.
- GCC exact ABI comparison and freestanding compilation passed on
  x86-32 and ARM926. Clang
  freestanding cross-compilation of the foundation passed for Windows
  x86, x86-64 and ARM64 (explicit Microsoft ABI adapter) and macOS x86-64
  and ARM64, including exact compatible type redeclarations against the
  compiler predefined types. These are compiler/ABI tests, not Windows or
  macOS execution.
- 436/436 aggregate tests passed with FAT interoperability, host W^X and
  Ed25519; 432 ordinary tests passed under ASan/UBSan (leak detection
  disabled); standalone foundation 49/49.
- Minimal root core still builds its original six archives, with the types
  interface introducing no library artifact. Signed FAT32 and unsigned FAT16
  dynamic-module QEMU smoke passed on x86 and ARM.
- W810i DB2010 signed Release card/LCD/keypad/user-service smoke passed:
  6646 sectors read, 6656 commands, zero writes and unchanged card, two
  keypad interrupts and all 38720 LCD pixels exact. No physical phone flashed.
- Doxygen and clang-format 19.1.7 passed.
