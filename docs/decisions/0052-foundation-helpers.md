# 0052 — Extract independent foundation helpers

## Decision

Extract repeated operations from real CNOR consumers instead of introducing
an independent copy of the kernel's mechanisms. The foundation project has no
dependency on a kernel, board, storage provider, allocator or hosted libc.

```text
ELF32 / Multiboot / FAT / MBR / Memory Stick / DTB / native images
                          |
                  cnor_binary
                          |
                    ordinary bytes

physical memory / deadline / block / ELF / DTB
                          |
                    cnor_math

RAM disk / block byte adapter / module arena / DTB / native manifest
                          |
                 cnor_memory_bytes

DTB / module manifest -> cnor_text (bounded termination)
```

The independent CMake targets are:

- `cnor_binary`: explicit little- and big-endian reads and writes for
  16-, 32- and 64-bit exact-width integers, without alignment assumptions,
  native structure casts, or a compiler-specific byte-swap intrinsic.
- `cnor_memory_bytes`: copy disjoint byte ranges, fill ordinary memory,
  and check all-zero data. These are not volatile MMIO functions or
  cryptographic erasure/comparison primitives.
- `cnor_math`: verify size and 64-bit intervals using subtraction,
  checked 64-bit addition, checked power-of-two size alignment and exact
  32-bit power-of-two shift. No division or heap is needed.
- Existing `cnor_text` now also locates a NUL inside a bounded extent and
  returns its inclusive byte count; missing NUL returns zero. Existing
  nonempty exact comparison is unchanged.

Raw byte readers/writers intentionally require the caller to validate
the readable or writable extent first. Parsing, permissions, buffer
ownership, storage and device policy remain in the original consumer.
No malformed-file check is replaced with unchecked pointer arithmetic.
The ordinary memory copy requires disjoint ranges; a zero byte count
permits null pointers. It makes no claim to a memmove operation.
The module arena retains its explicit volatile clearing and native sync.
No MMIO or crypto implementation is replaced by these helpers.

Previously exposed FAT word/dword and Multiboot word accessors, and the
block shift contract, remain compatible and delegate to the new helpers.
The physical allocator uses the same shift calculation. FDT alignment
checks and module-name padding use the common bounded routines.
Memory Stick command serialization uses the actual big-endian writer
rather than a second hand-written encoder. Hosted fixtures retain
independent encoders and compare known bytes, not just round trips.

Each mechanism is linked individually by consumers. The foundation project
can be built alone and used as a portable library source; no new
dependency on a kernel enters it. This is a reusable slice of CNOR,
not a new implementation of Legacy Helper.

## Verification

- 16 new tests (binary 5, byte memory 4, math 5, text 2), including
  unaligned input, exact endian vectors, guard bytes, zero-length buffers,
  overflow, invalid alignment and bounded termination.
- Standalone foundation 32/32; core 133, fs 62, device 36, runtime 28,
  system 69, platform 32 also passed. All 392 ordinary tests passed under
  AddressSanitizer and UndefinedBehaviorSanitizer (leak detection disabled).
- Aggregate 396/396 with external FAT16/FAT32, actual Linux W^X and RFC 8032
  Ed25519 tests. The default minimal kernel build does not pull in fs/device.
- Unsigned and signed Release x86 and ARM FAT32 native smoke passed;
  signed Debug on both architectures passed, with no unresolved ELF
  references. The unsigned x86 build remains independent of device code.
- W810i DB2010 card/LCD/keypad/user-service signed smoke passed in Release
  and Debug (6535/7255 sectors read, 6545/7265 commands, zero writes,
  unchanged image, two keypad IRQs and all 38720 LCD pixels exact).
  No physical phone was flashed.
- Doxygen and clang-format 19.1.7 passed. No unresolved libc calls in the
  freestanding helper archives inspected on x86.
