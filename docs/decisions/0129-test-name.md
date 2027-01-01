# 0129: Choose a test on a machine

An image always ran all its cases. Now the name or a pattern can come from outside:

```sh
CNOR_TEST_NAME="fs.fat16.*" ctest --test-dir build-arm-tests -R fat16 -V
CNOR_TEST_NAME=--list ctest --test-dir build-arm-tests -R fat16 -V
```

The environment carries the name, because CTest passes no arguments to a test. Use it with
`-R`: a program without such a case fails, as on a host, so that a misspelled name does
not look like a passed test.

## The parts

| Part | Purpose |
| --- | --- |
| `name` in `cnor_test_machine_t` | name, pattern, `--list`, or null for all cases |
| `cnor/test/machine/name.h` | finds the word `test=` in a command line |
| `adapters/boot/multiboot/command.h` | command line of a Multiboot loader |
| `targets/qemu/arm/semihost/command.h` | command line through semihosting |
| `tools/test-name.cmake` | takes the name from the environment for a runner |

The word has a prefix because QEMU puts the path of the image before it, and a path may
contain spaces. A board without a command line leaves `name` null and runs everything.

`cnor_test_machine_run` now calls the parts of LH directly instead of making up arguments
for `lh_test_main`.

## Limits

- CTest still registers one test for an image. The names of the cases are known only
  after the image ran, and a cross build must not need an emulator.
- A name consists of letters, digits and `_ . * -`. The runner refuses anything else.

## Verification

- On x86, Versatile/PB and DB2010 a full name, a pattern, `--list` and no name do what they
  should; an unknown name and one with a space fail.
- Without a name 65 images pass on x86 and on Versatile/PB, 62 on DB2010.
- The word and the Multiboot field have tests of their own, which also run on the boards.
- The hosted tests, Doxygen, the format and the smoke targets pass.
