# 0084 — Base is LH's primitive component

Rename the former primitive component from `components/types` to
`components/base`, and its interface target from `lh_types` to
`lh_base`. The latter names the actual foundational layer: primitive
types, their limits, configuration and compiler ABI selection. No other
mechanism becomes part of that layer. The other fourteen LH components
keep their existing dependencies and remain independently configurable.

CMake and Meson consumers now use the same base target. Public
`lh/...` include paths, typedefs, macros, functions and ABI remain
identical. The type-specific test suite names and compiler ABI override
are unchanged. No compatibility alias or duplicate base is introduced.

All source and header blobs are unchanged. Only the packaging directory
and build dependency names change.

Verification: direct base configuration and all five primitive tests,
standalone LH 59/59 under CMake/Meson, integrated CNOR 490/490 CTest and
456/456 Meson, freestanding LH without standard include paths, isolation
probe, formatting, Doxygen and 114 namespace markers. Real x86 and ARM
QEMU boot and ARM NOR XIP positive/negative smoke pass.
