# 0044 — Trusted native runtime modules via the existing lifecycle

## Decision

A built-in module and a dynamically loaded module both perform the
ordinary `cnor_module_t` contract. The boot-session mechanism remains
independent; the optional runtime namespace accepts the same
descriptor shape with one-at-a-time activation and withdrawal.
A runtime caller must not start a boot-owned module a second time.
The module dependency and lease mechanism reuses the existing
`cnor_service_registry` rather than implementing a second graph.

```text
              static descriptor
                     |
                     v
 source       ordinary cnor_module_t       active module lease
   |                 |                              |
   v                 v                              v
 optional VFS -> image loader -> runtime module namespace
                       |                  |
              native code backend     cnor_service registry
                       |                  |
              CPU-specific memory     dependencies / leases
```

The runtime stores active descriptors in a private bounded service
registry. Dependencies must already be active, identities must be
unique, and the same descriptor version applies to static and native
loaded modules. Start is serialized: a provisional registration is
inaccessible through runtime operations until activation succeeds;
failure rolls it back. The module callback is responsible for cleaning
up its own partially activated resources, as in the original contract.

Stop first withdraws the active entry. Existing dependents or live
leases prevent withdrawal, so the stop callback and code release do
not occur while a consumer has a valid reference. Entry identity is
checked by stable storage address; a copied entry cannot stop the
original. Consumers hold module leases for the entire lifetime of
module-owned pointers and callable interfaces, and never invoke its
lifecycle callbacks directly. A trusted stop callback must quiesce
its own hardware, callbacks, IRQs and resources before return.
There is no SMP or untrusted-code concurrency claim.

## Native image version 1

The independent little-endian CNOR container has a fixed 36-byte
header. All fields are unsigned 32-bit words:

| Offset | Field |
| --- | --- |
| 0 | Magic, bytes CNOR |
| 4 | Container format version |
| 8 | Required module descriptor ABI |
| 12 | Native ELF machine identifier |
| 16 | Nonzero module ID |
| 20 | Count of required IDs (at most 32) |
| 24 | Executable payload bytes |
| 28 | Start callback offset within payload |
| 32 | Optional stop callback offset, or all-ones sentinel |

The header is followed by the declared dependency IDs and exactly
the stated payload bytes. The parser rejects incorrect version,
machine, ABI, length, alignment, zero/duplicate/self dependencies,
and out-of-payload or equal callback offsets. It does not interpret
a raw native pointer stored in a file. Native stage callbacks
receive a validated borrowed view and must prepare separate
executable storage and typed lifecycle functions, including
instruction synchronization and the selected platform memory policy.

The image loader copies dependency IDs into its stable instance and
constructs an ordinary module descriptor. The source bytes may be
discarded immediately after staging. A missing dependency or failed
start releases the staged image; if native release fails, ownership
is retained so the caller can retry. A copied prepared instance cannot
release the original. Unload stops the registered module only after
its dependencies and leases permit withdrawal, then releases the
native code. A release-only retry does not invoke stop twice.

This is deliberately a trusted native PIC container, not general ELF
ET_REL/ET_DYN or macOS kext compatibility. Version one has no imports,
relocations, signature verification, discovery policy or arbitrary
untrusted module execution guarantee. Machine-specific executable
memory permissions and verified import/export contracts are a later
stage. The file adapter is optional: callers can load trusted bytes
without VFS, and the base kernel need not include module-image loading.

## Native proof

The same separate C99 module source is compiled as a native ELF for
each test machine with position-independent code, no unresolved
imports, no global data and no relocation tables. A linker script
constructs the version-one manifest and payload, and objcopy extracts
the independent module file. x86 Debug uses `-Og` for the module
fixture, retaining debug information while eliminating GCC's unused
GOT setup at `-O0`; the kernel remains a Debug build.

The common proof starts a static prerequisite and then loads the
file through the existing VFS. The actual independently compiled
start callback modifies a trusted caller-owned sentinel. The source
is closed and unmounted; the original file buffer is cleared.
The live dependent prevents shutdown of its prerequisite. With
a held module lease, unload is refused and code remains staged.
After the lease is released, the independent stop callback modifies
the sentinel again and the executable arena is cleared. The static
prerequisite can now be stopped. This is native execution, not a
callback substituted by the host tests.

The smoke code backend uses an exclusive 4 KiB aligned arena,
separate from the file buffer, and checks its flat execution profile
before staging or release. x86 synchronizes with CPUID; ARM926 uses
a write-buffer drain and instruction-cache/prefetch synchronization
with MMU and data cache disabled. These flat smoke backends do not
provide hardware-enforced W^X or production kernel loading policy.

x86/ARM Versatile opt in via `CNOR_QEMU_USE_DYNAMIC_MODULE=ON`.
Their independent module file is read through the temporary RAM
extent provider. The DB2010 build uses `CNOR_DB2010_USE_DYNAMIC_MODULE=ON`
with `CNOR_DB2010_USE_MSTICK=ON` and VFS: the generated native module
is copied by mtools into `/Long Program Folder/Runtime Module.cnm`
on the separate card. The ELF loader and the module loader reuse the
same verified card mount composition. The module remains active
after the card is powered off. No module code is embedded in the
DB2010 guest kernel. Required smoke marker:
`dynamic module load and unload OK`.

## Verification

Eleven independent hosted cases cover complete/truncated/malformed
headers, machine/ABI/offset/dependency validation, missing and duplicate
dependencies, stage/start errors, invalid callback results, retryable
rollback, VFS read and mount withdrawal, active leases, copied handles,
dependent shutdown refusal, retryable release and absent stop callback.
All 324 hosted tests (322 ordinary plus two FAT image tests) pass.
The eleven new cases pass ASan and UBSan with leak detection disabled
in the restricted runner. Strict C99, Doxygen, formatting and default
core-only build pass.

Actual Release, repeated Release and Debug module execution succeeds on
x86 and ARM Versatile/PB (DTB), alongside existing FAT32 and user-file
proofs. On DB2010/W810i, the card-backed module proof passes headless
Release and the full protected-user, LCD and keypad Release and Debug
compositions. The headless model reports 5,006 reads and 5,014
commands; the combined Release reports 6,430 reads and 6,440 commands,
Debug 7,105 reads and 7,115 commands. All have zero writes, powered-off
card and unchanged SHA-256. Full builds still have two observed
keypad IRQs, eighteen column reads and all 38,720 exact panel pixels.
The ordinary card-only build and controlled absent-card/bad-MBR
rejections remain successful. W810i itself was not changed or flashed.
