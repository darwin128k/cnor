# 0102: Give LH pixel encodings to the draw namespace

Pixel encodings are not a foundational primitive. In the original LH, colours,
images, rasterization and targets belong to the `draw` engine, and its design
leaves the target pixel format to the rasterizer. The two components move:

| Before | After |
| --- | --- |
| `components/pixel`, `lh_pixel` | `components/draw/pixel`, `lh_draw_pixel` |
| `components/pixel/format`, `lh_pixel_format` | `components/draw/pixel/format`, `lh_draw_pixel_format` |
| `lh/pixel.h`, `lh/pixel/format.h` | `lh/draw/pixel.h`, `lh/draw/pixel/format.h` |
| `lh_pixel_*`, `LH_PIXEL_*` | `lh_draw_pixel_*`, `LH_DRAW_PIXEL_*` |

`draw` is a semantic folder and contributes to every name; only `core` is
transparent. There is no combined `lh_draw` target. The boot framebuffer,
the display device and the DB2010 panel link only the pixel components, so
a later drawing engine does not become their dependency.

Encoding values, byte widths and behavior do not change. There are no aliases
for the previous names.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, both components build alone; the isolation
check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check pass;
DB2010 builds; Doxygen reports no warnings.
