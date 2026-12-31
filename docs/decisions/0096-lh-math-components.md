# 0096: Split checked LH arithmetic into independent components

LH is a set of small bricks, but `lh_math` still combined five mechanisms.
A caller that only validated an interval also imported multiplication,
rounding and shifts. Replace it with separately selectable components:

- `lh_math_range` validates intervals within an extent.
- `lh_math_add` adds with overflow detection.
- `lh_math_multiply` multiplies with overflow detection and no division.
- `lh_math_pow2` additionally owns the exact binary shift.
- `lh_math_align` additionally owns checked upward rounding. It validates
  the alignment through a private `lh_math_pow2` dependency.

The `lh_math` target and `lh/math.h` are removed without a compatibility
umbrella. Function names, signatures and results are unchanged. Each
consumer in core, fs, dev, platform and the LH memory view declares exactly
the components it calls, privately in CMake and as link-only transitive
dependencies in Meson.

The tests move with their functions. Rounding and shift cases join the
existing `math.align` and `math.pow2` programs, and the shift is now checked
at every bit position. This removes three separately registered cases.
Isolation probes verify that range does not expose multiplication and that
align does not expose its power-of-two dependency.

Verification on Windows x64: 493 aggregate CTest cases and 459 Meson cases
with GCC, every project and each of the five components built and tested
alone, the LH isolation check, and a Clang build of the portable projects
without standard headers. The component sources pass Clang syntax checks for
i386 and ARMv5TE. Native linking, QEMU and Doxygen were not run locally.
