# 0051 — Declare native fixture header dependencies

## Decision

The unsigned and signed native-module smoke fixtures use the same
driver descriptor type. After the project split, the signed probe inherited
the device include path from the catalog library, but the unsigned x86
probe did not. The latter failed to compile in GitHub Actions
run 52689385010; the other six jobs passed.

Introduce the device project's header-only CMake interface
`cnor_device_headers` and declare it for the separately compiled native
payload and for the kernel-side smoke probe, regardless of signing.
The payload also explicitly consumes the core header contract. There is
no dependency on the compiled device implementation for a type declaration
and no change to the kernel, module format, or authentication policy.

## Verification

- Release x86 and ARM Versatile/PB: actual native module load, execution,
  protection and unload passed with both the unsigned and Ed25519-signed
  FAT32 profiles. The signed profiles also resolved dependencies and
  bound the authenticated driver catalog.
- The unsigned x86 build produced no device implementation archive
  and no unresolved kernel ELF references.
- All 380 hosted tests and clang-format 19.1.7 passed.
- The change is limited to CMake usage requirements. The W810i emulator
  was verified in the preceding project-layout milestone, not rerun here.
