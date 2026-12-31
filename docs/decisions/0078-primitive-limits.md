# 0078 — Separate LH primitive types and limits

Each existing primitive family has a dedicated pair of public headers:
`lh/numeric/fixed/{types,limits}.h`, `lh/size/{types,limits}.h` and
`lh/address/{types,limits}.h`. The old combined numeric, size and address
headers under `lh/types/` are removed. The compiler ABI adapter, boolean
and null contracts remain separate. No unused general-purpose numeric
types or placeholder modules are introduced.

The limits headers define the existing guarded constants and can be
included without type declarations. Fixed integer limits still reject
nonstandard widths and ranges. Each types header uses the corresponding
limits and retains all compile-time signedness, width and range checks;
a consumer cannot bypass those checks by including only the types.
The size and address limits still use the compiler ABI adapter. A caller
using a limit now explicitly includes its owning header.

The C type names, constant names and values, data layouts, function
symbols and implementation behavior are unchanged. Only include paths,
header guards and organization change; CNOR consumers use the new paths.

The three standalone limit-header compile probes do not see any type
header and use disabled standard include paths. Both build systems reject
five incompatible configurations: wrong octet width, signedness, a wrong
fixed limit, a signed size type and a signed unsigned-pointer type.
The independent LH copy passed 59/59 tests in CMake and Meson and built
with standard headers disabled; the aggregate passed 490 CTest and
456 Meson cases. Formatting, Doxygen and 53 markers passed. Native
x86 and ARM Versatile smoke and read-only NOR XIP also passed.
