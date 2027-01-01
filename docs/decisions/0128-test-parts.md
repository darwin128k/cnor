# 0128: Build the test machines from parts

LH already consists of small parts here: the check, the filter, the report, the summary and
the run are separate. On the side of CNOR they had grown together. The `start.c` of each
board held its output, the end of the run and the message about an exception, and the ARM
boards repeated the last two. Now a board only chooses:

```c
static const cnor_test_machine_t machine = {
    {cnor_arm_semihost_console_write, lh_null}, cnor_arm_semihost_finish, lh_null};
```

| Part | Place | Knows about |
| --- | --- | --- |
| contract of a machine | `cnor/test/machine.h` | the writer contract of core |
| contract of the end | `cnor/test/machine/finish.h` | nothing |
| run of the list | `cnor/test/machine/run.h` | the contract and `lh_test` |
| end after an exception | `cnor/test/machine/fault.h` | the contract |
| `string.h` for tests | `tests/native/` | LH |
| exception vectors of ARM | `targets/arm/test/` | one function of the board |
| output through semihosting | `targets/qemu/arm/semihost/console.h` | semihosting |
| end through semihosting | `targets/qemu/arm/semihost/finish.h` | semihosting |
| start of QEMU and its verdict | `tools/run-qemu-test.cmake` | three variables |

`machine.h` is now only data. In CMake `cnor_test_string`, `cnor_test_machine_run` and
`cnor_test_machine_fault` are separate libraries, and a board links those it uses: x86 does
not catch exceptions and takes no `fault`.

`cmake/tests.cmake` only decides where the tests run. `cmake/tests/host.cmake` and
`cmake/tests/machine.cmake` each know one place and nothing of the other. The declaration
of a test program does not change.

## Boundaries

- A mechanism used by one board stays with that board, such as the exit device of the PC.
  It becomes a part when a second board needs it.
- A real device needs a writer, an end and a runner of its own. All other parts stay.
- A single case still cannot be chosen from outside on a machine.

## Verification

- Two parts have tests of their own: the end after an exception, which also runs on the
  boards, and the output through semihosting with a simulated call.
- 64 images pass on x86 and on Versatile/PB, 61 on DB2010 with 3 programs disabled.
- On DB2010 and Versatile/PB a wrong expectation, an undefined instruction, an unaligned
  access and an endless loop each still fail the CTest test.
- The hosted tests, Meson, Doxygen and the format pass.
