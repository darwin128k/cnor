# 0130: Update LH after its C test migration

Move the `libs/lh` gitlink from `22924a8` to `c249aa4`. LH 0.5.0 now runs its own
suite in C on `lh_test`, with the full CI matrix enabled on that branch. CNOR keeps
using `lh_core` for production and `lh_test` only for tests. No CNOR API, board
adapter or dependency direction changes.

## Verification

- LH CI: all eleven jobs passed, including the Cortex-M0 archive and symbol checks.
- CNOR on Linux with GCC 14.2 and CMake 3.31.6: all 558 Release cases passed.
- CNOR Debug with `CNOR_TEST_HOST_WX=ON`: all 559 cases passed.
- The cross-platform and native-board builds of this pin are to be checked by CNOR CI.
