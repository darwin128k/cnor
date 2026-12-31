# 0092: Separate native bitwise arithmetic from checked word operations

The header-only `lh_math_bit` component owns `lh/math/bit.h` and the
six C99 bitwise expressions: AND, OR, XOR, NOT, SHL and SHR. It has no
library dependencies, does not impose a type or word size, and evaluates
each argument once. Native integer promotions and shift preconditions
remain part of its documented contract.

The independent `lh_bit_ops` component owns `lh/bit/ops.h`.
It provides 32-bit and 64-bit masks, low masks, bit tests, and set,
clear and flip operations. Out-of-range positions return zero or false
for queries and leave the input unchanged for updates. Low-mask counts
saturate at the word width. No invalid shift is evaluated. The public
contract depends on the exact-width LH primitives; it privately consumes
the native math/bit expressions. It does not import checked arithmetic
or expose math/bit headers to callers.

Both libraries have independent CMake ownership and mirrored Meson targets.
No existing CNOR or LH consumers are migrated in this change.
Future rotate, scan and other extended operations can own separate targets;
hardware register and protocol masks stay with their respective contracts.

Verification: 494 aggregate CTest cases, 460 Meson cases, 63 standalone LH
cases, both components configured independently, negative dependency
probes, GCC and Clang strict C99 without standard include paths, UBSan,
freestanding x86 and ARM926 compilation, Doxygen and formatting.
