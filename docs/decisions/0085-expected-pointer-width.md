# 0085 — Expected object-pointer width is a build contract

LH base owns the object-pointer width contract in `lh/address/width.h`.
CMake accepts `LH_POINTER_BITS`, and the optional Meson build accepts
`lh_pointer_bits`. Both default to zero (automatic). An explicit positive
width is an expectation, never a request to change the pointer type.

The base interface propagates the expected width to consumers. A compile
probe validates it using the actual target flags, including `-m32` when
the host compiler otherwise defaults to 64 bits. The header independently
checks the option and actual-width expression against `sizeof(void *)`
and the existing octet contract. Core's boot contract includes this
check, and pointer-sized integer types retain their existing ABI checks.
Native x86 Multiboot and ARM926 profiles require 32 bits and reject a
conflicting explicit value.

The actual width expression is a C integer constant expression, not a
preprocessor constant. The expected width can be used in preprocessor
conditions; zero denotes automatic selection. No standard headers or
runtime dependencies are introduced.

Tests cover an explicit correct width, reconfiguration with an incorrect
width in the same build tree, a deliberately wrong width and a forged
actual-width expression in both build systems. The real x86 and ARM
profiles validate a 32-bit width, not the host compiler default. The
core's ABI and public structure layouts are unchanged.

Verification: 490/490 integrated CTest and 456/456 Meson cases in
automatic mode; 456/456 Meson cases with an explicit 64-bit expectation;
133/133 standalone core cases and 59/59 standalone LH cases with that
expectation. A conflicting 32-bit host setting, a reconfigured stale
setting, an overridden option and a forced 64-bit native x86 setting
were rejected. Both native core compile commands contained
`LH_POINTER_BITS=32`; x86, ARM926 and NOR XIP smoke cases passed with
the NOR images unchanged. Freestanding no-standard-header LH,
isolation, Doxygen, formatting and all 114 namespace markers passed.
