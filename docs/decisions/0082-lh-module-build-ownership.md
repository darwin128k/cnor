# 0082 — LH owns its module builds

LH already had separate CMake libraries, but its Meson root listed every
implementation and both roots listed all hosted test sources and cases.
Both entry points now compose directories rather than implementation files.

Each of the eleven existing library targets owns its local CMake and Meson
definition. Each test directory owns its own executable and registrations.
The ELF fixture remains opt-in and available to consumer tests even when LH
tests are disabled. The public include paths, symbols, target names and
dependency lists are preserved. No C source or header was changed.

A consumer can link an individual target. For example, building only
`lh_memory_view_tests` from a copied, standalone LH tree produces exactly
`liblh_memory_view.a` and `liblh_math.a`, and runs three focused tests in
both CMake and Meson. The root does not compile an all-in-one library.
The shared public include tree is retained in this change; physically
isolating headers would be a separate dependency audit.

Verification: standalone LH 59/59 tests in both builds, complete CNOR
490/490 CTest and 456/456 Meson cases, and the narrow copied build in both
tools. CI runs the standalone narrow CMake check as a regression guard.
