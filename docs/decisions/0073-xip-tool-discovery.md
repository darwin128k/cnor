# 0073 — Discover the ARM emulator for the XIP smoke target

The 0071 and 0072 CI runs built the XIP ELF and both synthetic NOR images
successfully, but stopped before starting QEMU. The smoke target forwards
the optional emulator path as a CMake command-line definition. An empty
definition is a cache entry; clearing only the normal variable does not
permit `find_program` to search.

Clear both entries when no explicit emulator path is supplied, as the
existing RAM-loaded smoke script does. Keep an explicit emulator selection
unchanged. Report missing QEMU and missing cross nm separately. The cross
nm still comes from the ARM toolchain; no kernel or platform API changes
are needed.

Reproduced the original failure using the CI configuration with no
emulator override and confirmed that cross nm was already available.
With the fix, QEMU 10.0.13 was discovered automatically in Release, and
an explicit path worked in Debug. Both runs observed the NOR kernel entry,
required the correct initialized and zeroed RAM, rejected the corrupted
NOR fixture before entry, and verified unchanged image hashes.

Missing-emulator and missing-nm invocations report their respective
diagnostics and fail. All 490 hosted tests, formatting, 53 namespace
markers and Doxygen passed. The existing CI invocation continues to
exercise automatic discovery.
