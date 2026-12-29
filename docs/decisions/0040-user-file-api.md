# 0040 — Process-local user file tokens and checked bidirectional copy

## Decision

The optional user file layer composes the existing VFS with a trusted
per-process pathname policy. A grant names a canonical absolute file path
and the maximum permitted access mode. The kernel copies a bounded
terminated pathname from the current process before testing the exact grant.
A granted path may be opened only in an authorized mode, and VFS/provider
access checks remain in force. There is no global filesystem access
or exposure of a mount, native open cookie or kernel pointer to user code.

```text
 unprivileged user process
       open / read / write / seek / size / close
                         |
     trusted per-process file token namespace
          /                              \
 bounded checked user copy          native VFS open file
          |                              |
 owned private page mappings        independent fs provider
                                         |
                                   logical block device
```

Files use a separate process-local token namespace from device service
handles; both APIs carry only register words. Tokens never repeat during
a process lifetime even when a native slot is reused. Exhaustion returns
unavailable. The kernel owns the stable intrusive VFS file structures,
and terminal detach seals the namespace and closes all files before
private memory is released. Failed provider close retains the binding
for retry and prevents unmount.

The initial register ABI is deliberately bounded:

| Number | Operation | First argument | Second argument | Result |
| --- | --- | --- | --- | --- |
| 0x110 | OPEN | User address of terminated pathname (max 128 bytes including zero) | Read, write or read/write mode | File token |
| 0x111 | READ | File token | User address of transfer request | Actual bytes, zero at EOF |
| 0x112 | WRITE | File token | User address of transfer request | Actual bytes |
| 0x113 | SEEK | File token | Absolute unsigned 32-bit offset | Status |
| 0x114 | CLOSE | File token | Zero | Status |
| 0x115 | SIZE | File token | Zero | File length if representable |

Each transfer request is two little-endian 32-bit words: user buffer
address and byte count. The request itself is copied and decoded before
use. The kernel bounds each transfer by its supplied scratch capacity.
It validates the entire user range for address wrap, owned live pages
and user readability; copy-to-user additionally requires user write
permission on every covered page. Native copy callbacks verify the active
address-space identity. Invalid ranges never reach the filesystem provider.
For writes, checked data is copied into kernel scratch before VFS sees it.
For reads, VFS writes into kernel scratch, never directly into user memory.
If a native copy-to-user unexpectedly fails, the cursor is restored for
retry; the partially modified destination is not claimed to be atomic.
Zero-byte operations require a valid descriptor and mode but do not
access a user data buffer.

This is not a POSIX ABI or a persistent filesystem format. The grant
policy is exact pathname access in the trusted namespace, not Unix
permissions, dynamic directory discovery or capability inheritance.
Creation, deletion, directory enumeration, 64-bit user seeks and
asynchronous disk operations remain future work.

## Native proof

With the existing optional `CNOR_QEMU_USE_VFS=ON` build, the shared
native process probe loads the separate ELF via the VFS loader. The
same unprivileged C99 application runs on x86 and ARM, opening a granted
file, writing an eight-byte payload, querying length, seeking and reading
it back, and observing EOF.

It also rejects an existing secret file without a grant, write access to
a read-only grant, invalid pathname addresses, writes through a read-only
token, a read destination in its read-only executable mapping, wrapping
ranges and stale closed tokens. The negative reads must not consume
the cursor. It deliberately exits leaving a new file handle open.
Terminal detach closes it; all private frames are returned and reacquired,
and the kernel independently checks the bytes on the RAM disk and
neighboring protected file contents before unmounting.

The ordinary no-VFS fixture excludes the file application and user
file layer. The opt-in x86 and ARM smoke scripts require the new
`VFS user file ABI OK` marker. The commands in
[Decision 0039](0039-block-vfs.md) reproduce the same optional builds.

## Verification

Nine additional hosted cases cover exact pathname grants, invalid paths,
separate token namespaces, exhaustion, terminal cleanup and retry,
invalid descriptors and transfer bounds, checked cross-page round trip,
permission rejection and cursor rollback after copy failure.

263/263 hosted tests pass. Native x86 and ARM Versatile/PB DTB
Release, repeated Release and Debug boots report the user file ABI
marker; ordinary no-VFS x86 and ARM boots pass too. The full DB2010
model at W810i CNOR branch 1063859 also passes Release, repeated
Release and Debug with VFS and user file calls enabled, followed by
the existing protected user input wait/cancellation and LCD proof:
two real IRQs, eighteen column reads and all 38,720 observed panel
pixels. No W810i repository change was needed. Strict Doxygen,
formatting and core-only builds pass, and the native VFS images
have no unresolved symbols.
