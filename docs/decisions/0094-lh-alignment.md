# 0094: Share power-of-two alignment relations

Introduce `lh_math_align`, independently selectable with public
`lh/math/align.h`. It answers three questions about a value and a
power-of-two boundary: whether the value is aligned, how far it lies past
the preceding boundary, and where that boundary is. One 64-bit form serves
every caller, because narrower unsigned operands widen without loss.
The component depends only on primitive LH types.

Callers validate the alignment before asking, as they did previously.
Checked upward rounding can overflow and stays in `lh_math`.

Replace the handwritten low-bit masks in ELF32, physical and virtual
memory, process pages, process loading, user memory, executable mapping,
module image parsing, block byte ranges and FAT reads and writes.
ELF alignment zero and one retain their special meaning. No public CNOR
signature, data layout or protocol changes.

Page-table masks and target layouts in the platform project keep their own
expressions: they describe hardware formats, not portable arithmetic.

The standalone test compares every power of two with an independent
remainder at zero, around the first boundary and at the 64-bit limit.
An isolation probe verifies that the component does not expose `lh/math.h`.

Verification on Windows x64: 496 aggregate CTest cases and 462 Meson cases
with GCC, standalone LH, core, fs, dev and runtime builds with their tests,
and a Clang build of the portable projects without standard headers.
Native x86 and ARM targets, QEMU and Doxygen were not run locally.
