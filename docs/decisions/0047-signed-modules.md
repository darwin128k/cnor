# 0047 — Authenticated native module entry with optional Ed25519 backend

## Decision

An ABI-compatible native image is not necessarily a trusted image.
Executable memory sealing and service lifetime checks solve different
problems than authentication. Add a separate, optional authenticated
entry before the existing native module image loader.

```text
 untrusted byte buffer / optional VFS source
                      |
           bounded signed-envelope parser
                      |
      trusted verification backend + key policy
             |                         |
       reject before stage        valid signature
                                       |
                    ordinary CNOR native image parser
                                       |
                        exact-version bindings
                                       |
                    executable arena / module runtime
```

The authenticated entry never tries unsigned loading after failure.
The parser checks its complete envelope length before invoking the
verifier. The signature covers all envelope metadata and all inner
native image bytes, including dependencies, imports, exports and
executable payload. Authentication must succeed before the ordinary
loader receives the inner image, so an untrusted file cannot allocate
or copy executable code through this entry.

The caller supplies exclusive stable bytes for the duration of the
operation. The separate optional file adapter reads the complete
source into caller-owned scratch, so changing the storage after
authentication cannot change the image supplied to native staging.
Both signed and explicitly trusted file loaders reuse one bounded
complete-file reader. Normal image versions one and two, module
lifecycle, service registry and executable-memory backend remain
unchanged.

## Signed envelope version one

All six header fields are little-endian unsigned 32-bit words:

| Offset | Field |
| --- | --- |
| 0 | Magic, bytes CNSG |
| 4 | Envelope version 1 |
| 8 | Signature algorithm identity |
| 12 | Nonzero locally provisioned trusted key identity |
| 16 | Nonzero inner native image byte length |
| 20 | Nonzero detached signature byte length |

The header is exactly 24 bytes, then the complete inner image,
then the detached signature. The message verified by the backend
is exactly the header plus inner image, excluding the signature
bytes themselves. There are no trailing bytes, native pointers
or image-provided trusted keys. Invalid length, bad magic/version,
unknown key or algorithm, corrupted signature and any changed
authenticated byte fail closed. The generic detached signature
bound defaults to 4,096 bytes. Algorithm 1 is pure Ed25519 as
specified by RFC 8032 (32-byte public key, 64-byte signature).

The verifier callback receives the exact algorithm and key identity,
message and detached signature. A selected verifier can enforce a
different trusted key policy or delegate to appropriately capable
hardware. It must not regard a key supplied by the file as trusted.
The authenticated entry returns CNOR_AUTH_FAILED on malformed or
unverified envelopes, before the existing native lifecycle receives
them. A successful signature does not excuse a malformed inner ABI.

## Optional cryptography adapter

Use the standard Ed25519 verifier from Monocypher 4.0.3 rather than
writing cryptographic primitives inside CNOR. The independent
`cnor_module_ed25519` adapter accepts an immutable, externally
provisioned table of distinct nonzero key IDs and public keys; it
rejects unknown keys, other algorithms and wrong signature lengths.
The elementary check against zero and encoded identity is not a
general public-key certification procedure. Only legitimately
generated and trusted keys may be provisioned.

The external upstream source is supplied explicitly with
`CNOR_MONOCYPHER_SOURCE_DIR`. The build verifies SHA-256 hashes of
the four upstream C/header files at commit
`ab2b16dd619ad5f6979a4fbe69cfa324a6fcc35f` (tag 4.0.3).
It does not download upstream automatically, copy upstream code into
CNOR, or make it a dependency of the default kernel. If checking out
on a platform that rewrites newlines, preserve upstream LF bytes.
The provider is dual-licensed BSD-2-Clause or CC0-1.0; its upstream
license notices stay in the separately supplied checkout.

References:
- [RFC 8032 Ed25519 and test vectors](https://www.rfc-editor.org/rfc/rfc8032)
- [Monocypher Ed25519 API](https://monocypher.org/manual/ed25519)
- [Monocypher 4.0.3 pinned source](https://github.com/LoupVaillant/Monocypher/tree/ab2b16dd619ad5f6979a4fbe69cfa324a6fcc35f)
- [Upstream known issues](https://monocypher.org/bugs)

Only verification using public inputs is linked into the signed native
smoke target. Upstream code is compiled into function/data sections
and unused algorithms and signing code are discarded by the native
linker. A tiny native-only compiler-runtime memset shim handles
aggregate initialization on freestanding ARM; no hosted libc is
required by the portable code. Upstream's documented comparison timing
issue concerns the comparison result, which is not secret in this
public-key verification use. No private signing keys enter the guest.

## Native signed fixture

Set `CNOR_QEMU_USE_SIGNED_MODULE=ON` in an existing native dynamic
module smoke build and supply the pinned Monocypher checkout. The
existing independently compiled module is wrapped using a small
host-only C99 envelope tool. OpenSSL creates a fresh ephemeral test
Ed25519 key, signs the exact message and exports its public key. The
private key is removed after signature generation and never embedded
in CNOR or committed. The generated kernel public-key initializer is
paired with the signed fixture; this is a reproducible procedure, not
a fixed byte-for-byte output across builds or a production trust root.

The native proof reads the complete file through VFS and first
rejects the unsigned inner image, an unknown key ID, one modified
payload byte and a changed signature, with no prepared executable
image or active runtime entry. It then uses the real signed VFS
loader to authenticate the genuine independently linked file, seal
it under the existing supervisor write protection, run the imported
service and exported result checks, and unload it. The DB2010 card
composition reads the signed envelope from the external FAT32 Memory
Stick, not a copy linked into the kernel. A single build target owns
the signed envelope and public-key generation before card creation to
prevent parallel key-generation races.

Required native marker: `signed module authentication OK`.
The previous write-protection and dynamic module lifecycle markers
remain mandatory. Unsigned trusted fixture builds still work when
the signed profile is deliberately disabled.

## Limitations

This is an opt-in authenticated loader, not secure boot, privilege
isolation, a production signing infrastructure or a blanket ban on
all explicitly trusted native loading APIs. Platform composition
chooses where signed policy is mandatory. Revocation/rotation and
rollback prevention require a separately trusted key/version policy.
A signed module is still privileged native code. The key store,
verifier, source-buffer ownership and runtime serialization are part
of the trust boundary.

The current native smoke keys are ephemeral and are never intended
for production module distribution. No phone was physically flashed.

## Verification

Five focused hosted envelope cases cover malformed/truncated lengths,
authentication failure before staging, modification of header/payload/
signature, valid authentication with incompatible inner ABI, ordinary
lifecycle and VFS source lifetime. The independent RFC 8032 section
7.1 Test 2 signature proves Ed25519 compatibility; wrong keys,
algorithm, size, message and signature are rejected. The mock
envelope verifier tests only the generic policy/ordering contract;
the actual cryptographic verification is exercised by the optional
Ed25519 adapter and all signed native smoke profiles.

All 344 local tests passed: 340 ordinary C99 tests without any
cryptography dependency, two independent FAT images, one Linux host
W^X test and the optional real Ed25519 interoperability test.
The 23 runtime/image and Ed25519 cases passed ASan/UBSan with leak
detection disabled in the restricted runner. Default core-only
build, formatting and Doxygen pass.

Actual signed native x86, ARM Versatile/PB and DB2010/W810i Release
and Debug builds passed all authentication, protection and lifecycle
markers. OpenSSL independently verified each of the six detached
signatures generated for those builds; the native ELF files contain
the Ed25519 verifier but no signing/key-generation symbols or
unresolved references. No ephemeral private key files remained.
The existing unsigned x86 and ARM native smoke profiles also passed
without the optional crypto provider.

The complete card, LCD, keypad and protected user service DB2010
compositions read 6,431/6,441 and 7,114/7,124 card sectors/commands
in Release and Debug respectively, zero writes and unchanged images.
Each still verified two keypad IRQs, eighteen column reads and all
38,720 exact panel pixels.
