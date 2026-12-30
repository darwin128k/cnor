# 0053 — Bounded buffers, checked sizes and Unicode

## Decision

Reuse independently selectable foundation mechanisms without moving any
filesystem or display policy into foundation.

```text
ELF32 / DTB / executable arena
        |
cnor_memory_view -> cnor_math
                          ^
                          |
                 display row extents

FAT filename policy
       |          |
cnor_text_utf8  cnor_text_utf16
       |          |
       +-- Unicode scalar limits (header only)
```

- `cnor_memory_view` returns a borrowed pointer to a checked readable or
  writable subrange. The endpoint is validated before pointer arithmetic.
  An empty range at the end yields a one-past pointer; null input fails.
  The caller must provide a real accessible extent, own the storage and
  preserve its lifetime. This does not validate arbitrary memory addresses.
- `cnor_math_multiply_size` computes a checked product without division,
  widening arithmetic, compiler builtins or allocation. Shift-and-add
  checks each doubling and addition before it happens. On failure it
  leaves the output unchanged, including products that exceed SIZE_MAX.
- `cnor_text_utf8` and `cnor_text_utf16` are separate independent targets.
  Each decodes and encodes a single Unicode scalar within an explicit extent.
  UTF-8 rejects non-shortest forms, invalid continuations, surrogate scalars
  and values above U+10FFFF. UTF-16 rejects isolated or misordered surrogate
  units. UTF-16 units are native order; on-disk endian conversion is still
  the caller's job. A successful result states the exact number of consumed
  or produced units; zero means failure, with no modification of the scalar
  output or destination. U+0000 is valid data. Neither encoding adds a
  terminator, normalizes text, performs case folding or enforces filename
  policy. Unicode noncharacters are valid scalar values here.

FAT uses UTF-8 decoding and UTF-16 encoding from foundation, replacing its
private conversion implementation and limits. It still owns the canonical
component policy, forbidden characters, 255-unit bound, ASCII case folding,
8.3 alias generation and VFAT checksum/padding validation. The component
scan is bounded by the maximum UTF-8 encoding width and the FAT unit limit.
A supplementary scalar counts as two UTF-16 units, not four bytes or one
unit. The decoder cannot consume a separator belonging to the next
component. Matching on-disk UTF-16 units remains exact after ASCII folding.

ELF32 borrows complete program header ranges after checking the table
offset and the product of the index and record size. DTB borrows a
complete aligned cell before decoding it. The executable arena borrows
its writable padding without altering overlap checks, sealing, volatile
clearing or native synchronization. Display validates both row width in
bytes and the final row offset using checked multiplication, then checks
the whole row range. Device callbacks are not invoked on invalid geometry.

These functions are deliberately small: no blanket include, dynamic
allocation, hosted runtime, filesystem, board or UI dependency. Do not
substitute a borrowed byte view for user memory access validation, MMIO or
ownership tracking.

## Verification

- 14 new cases: 12 foundation checks (view 3, multiplication 1, UTF-8 4,
  UTF-16 4), supplementary FAT component boundary and display overflow.
  Both encoding roundtrip tests independently exercise every scalar value;
  known-byte vectors and malformed/truncated inputs check the contracts.
- 410/410 aggregate tests passed with independently generated FAT16/FAT32
  images, Linux W^X and RFC 8032 Ed25519 tests. All 406 ordinary tests
  passed under AddressSanitizer and UndefinedBehaviorSanitizer (leak
  detection disabled).
- Standalone projects passed: foundation 44, core 133, fs 63, device 37,
  runtime 28, system 69, platform 32. The minimal root kernel build still
  excludes FS, device, UTF encoding and byte view implementations.
- Native x86 and ARM FAT32 smoke passed with unsigned and signed Release
  images and signed Debug images. Each of the six kernel ELFs has no
  unresolved symbols. The new freestanding helper archives have no hosted
  runtime references; the view has only its declared arithmetic dependency.
- Doxygen and clang-format 19.1.7 passed.
- W810i DB2010 emulator signed Release and Debug card/LCD/keypad/user-service
  smoke passed, 6535/7255 sectors read, 6545/7265 commands, zero writes and
  unchanged image, two keypad interrupts and all 38720 LCD pixels exact.
  Both DB2010 kernel ELFs have no unresolved symbols. No physical phone
  was flashed.
- Root selections foundation, core and fs also built separately, with
  9, 35 and 17 archives respectively.
