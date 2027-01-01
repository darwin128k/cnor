# 0126: Run the tests without an operating system

The test programs of decision 0125 now also run on a bare machine. A build for a board
with `BUILD_TESTING=ON`, which used to be refused, makes one bootable image of every
program and registers it with CTest. So far these boards are x86 Multiboot and ARM
Versatile/PB, both in QEMU.

```text
RUN     fs.fat32.grow_stamp
RUN     fs.fat32.grow_sequential
32 passed, 0 failed, 0 skipped
```

The sources of the tests, `cnor_add_tests` and the names are the same as on a host. Only
what stands below `lh_test` changes.

## The machine

`cnor/test/machine.h` is all that a board has to offer:

| Member | Purpose |
| --- | --- |
| `console` | takes the bytes of the report, the writer contract of core |
| `finish` | tells the result to the outside and ends the machine |
| `context` | state of the board for `finish` |

The board starts, fills the structure and calls `cnor_test_machine_run`. In CMake it
provides one target, `cnor_test_machine`: a library with the startup code, the options to
link an image, and the property `CNOR_TEST_RUNNER`, a script that runs an image. Another
emulator, or a real device with a loader, needs another script and no change elsewhere.

| Board | Report | Result |
| --- | --- | --- |
| x86 Multiboot | 16550 serial port | `isa-debug-exit` |
| ARM Versatile/PB | PL011 | semihosting |

An image runs all its cases, because starting a machine for each of them would take
longer than the cases. It prints the name of every case before it starts. If a case takes
the machine down, the last name is the one to look at.

- On ARM every exception ends the run with a message. Unaligned accesses raise one too;
  on a host such a mistake would go unnoticed.
- On x86 an exception resets the machine, which ends QEMU without the code for success.
- After two minutes the script ends QEMU. A machine that hangs is a failed test.

## What changed in the tests

- They use the types of LH. `size_t` and `uint32_t` of the compiler are different types
  from `lh_usize_t` and `lh_u32_t` on 32-bit targets, so callbacks did not match.
- They no longer print or format text themselves.
- `string.h` of a board is a small one in `tests/native/`, made of the functions of LH,
  with a test of its own. Parts of CNOR cannot see it.
- The stacks of the two startup files have a size that a test image may enlarge.

## Limits

- Six programs stay on the host: four drivers with simulated registers, which would
  replace the access functions of the board itself, the ext2 image and the W^X test.
- Test images link the arithmetic helpers of the compiler (`libgcc`) on x86 as well.
  That a kernel does not need them is still shown by the smoke targets.
- The images run with the MMU and caches off, in supervisor mode and without
  interrupts. The smoke targets cover those parts.
- DB2010 and the NOR XIP profile have no test machine yet.
- A single case cannot be chosen from outside.
- The x86 smoke kernel itself does not link in Debug, with or without the tests: the
  messages of LH asserts divide 64-bit numbers. This is older than this decision. The
  test images are not affected.

## Verification

- QEMU: 63 images with 540 cases pass on each of x86 and ARM, in Release and Debug.
- On both boards a wrong expectation, an exception and an endless loop each fail the CTest
  test. The first shows both values, the others the name of the case.
- The first run on ARM found a mistake in the new `memset`: it returned the end of the
  buffer, as the function of LH does. Its test now checks that.
- The hosted tests, the sanitizers, Doxygen and every QEMU smoke profile still pass.
