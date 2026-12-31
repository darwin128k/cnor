# 0076 — Remove the Meson dependency-directory override

The former foundation was subsequently extracted as the independent LH
library; see [Decision 0077](0077-independent-lh.md).

The internal projects are now under `components/`, so the temporary
`subproject_dir: 'external'` workaround from decision 0074 is obsolete.
Use Meson's normal dependency discovery and continue to compose CNOR's
internal projects with their own build files.

No wrap dependencies are required or downloaded by this configuration.
No external directory is created. This does not change the separate
optional Monocypher checkout used by the CMake signed-module profile.
Public contracts, source layout and CMake are unchanged.

Meson 1.7.0 configured from the repository root and passed 456/456 tests.
A foundation/fs selection passed 173/173. The reference CMake build
passed 490/490 tests and the namespace check found all 53 markers.
