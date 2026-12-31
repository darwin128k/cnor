# 0091: Generic type properties at the base layer

Generic type properties are a foundation, not a miscellaneous utility
module. An independently selectable header-only component,
`components/base/type` (`lh_base_type`), owns `lh/base/type.h` and the
`LH_BASE_TYPE_*` contracts. It depends only on `lh_compiler`.
The primitive `lh_base` component depends on it; neither math nor bit
algorithms are required by the type properties.

Native C byte width is reported through `lh/compiler/byte.h`.
Fixed-width primitive limits still require eight-bit bytes and retain
literal preprocessor-verifiable values. The native primitive declarations
validate sizes, signedness and highest-bit values against those limits.
Pointer widths remain independently checked against the actual compiler ABI.

The generic operations provide size, object representation width, casts,
typed zero/one/negative one, integer signedness and the highest-bit index
and value. Highest-bit values require padding-free integer types and
two's-complement signed types; the formula avoids a shift into the signed
sign bit. Fixed integer properties are C99 integer constant expressions.
No runtime implementation or standard header dependency is introduced.

Verification: standalone type, base and full LH builds, negative include
isolation and byte-width checks, 492 aggregate CTest cases and 458 Meson
cases, GCC and Clang, UBSan for the hosted type tests, freestanding x86 and
ARM926 compile probes, generated documentation and formatting.
