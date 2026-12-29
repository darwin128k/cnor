# 0039 — Independent block devices, VFS and file-backed ELF loading

## Decision

Storage transport and filesystem policy remain different optional
mechanisms. The block contract exposes fixed power-of-two logical block
geometry, synchronous whole-block reads and optional writes/flush.
Before calling a provider it verifies capacity, block range and caller
buffer bounds, without overflowing the 64-bit byte address space.
A read-only provider has no write callback. Failed writes may be
partial; successful flush means only what the provider guarantees.

The separate byte adapter performs arbitrary byte-range reads and
read-modify-write of partial sectors, preserving neighboring bytes.
It uses caller-owned disjoint sector scratch and requires serialization
of the complete transfer. The RAM-disk backend only copies between
caller-owned storage and validated buffers; it neither allocates
memory nor claims nonvolatile persistence.

```text
 existing ELF loader
          ^
 optional VFS file loader
          ^
    VFS open / read / write / seek / close
          |
 named mount + native filesystem contract
          |
 minimal fixed-extent filesystem
          |
    checked block-byte adapter
          |
       cnor.block
          |
 RAM disk / future hardware storage
```

The VFS owns a bounded mount namespace with canonical absolute
`/mount/path` names. Filesystem callbacks receive only the validated
relative path. Empty components, dot/dot-dot, backslash and control
characters are rejected; there is no symlink or traversal policy yet.
Native open files are stable intrusive bindings with separate cursors
and explicit access modes. A copied or closed handle cannot invoke a
provider. Successful transfers advance only their own cursor; EOF
returns zero bytes. A failed close retains its tracked file so cleanup
can retry. A mount cannot be removed while it has live files.

The first filesystem adapter is deliberately a **pre-provisioned extent
volume**, not a new disk format: immutable paths, offsets and reserved
capacities are provided by the caller, with mutable file lengths held
in RAM. It rejects duplicate paths, overlapping or out-of-medium extents.
Reads and writes go through the logical block contract. An existing
writable file can extend within its reserved capacity, but sparse holes,
file creation/deletion, directory mutation, allocation and persistent
metadata are not implemented. The VFS does not depend on this adapter;
other filesystem providers can implement its native operations.

The new optional file-backed ELF reader borrows an already open file
and caller-owned bounded scratch. It queries size, seeks to zero and
reads the entire file, accepting short successful reads but rejecting
premature EOF and insufficient scratch. Only then does it invoke the
unchanged static ELF32 validator and page loader. The caller retains
file lifetime and serialization. Ordinary kernel builds remain
independent of VFS, the block layer, and the filesystem adapter.

## Native proof

With `CNOR_QEMU_USE_VFS=ON`, the common smoke fixture copies the independently
linked test ELF into a pre-provisioned RAM-disk file **through VFS write**,
closes it, opens it read-only and launches it through the file loader.
The real native programs, isolation tests, cancellation and private frame
reclamation run unchanged. The source bytes are still embedded test input;
production boot from external storage is not claimed. A bounded 128 KiB
fixture accommodates the ARM ELF linker's file alignment in Release
and Debug. The default fixture without the option retains the original
in-memory ELF path.

```sh
cmake -S . -B build-x86-vfs -DCNOR_BUILD_X86_MULTIBOOT=ON \
  -DBUILD_TESTING=OFF -DCNOR_QEMU_USE_VFS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-x86-vfs --target cnor_x86_smoke

cmake -S . -B build-arm-vfs \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake \
  -DCNOR_BUILD_ARM_VERSATILE=ON -DBUILD_TESTING=OFF \
  -DCNOR_VERSATILE_USE_DTB=ON -DCNOR_QEMU_USE_VFS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-arm-vfs --target cnor_arm_smoke
```

The same flag is available for the DB2010 smoke build; its combined user
device image links successfully with the optional VFS, but this milestone
did not execute that model. The user-facing file descriptor syscall layer,
persistent disk formats and actual storage drivers remain subsequent steps.

## Verification

254/254 hosted cases pass, including logical geometry, invalid transfers,
partial-sector preservation, read-only media, mount isolation, path
boundaries, per-open cursor/permissions, copied file rejection, close
retry, extent overlap and size validation, and ELF file load, short read,
bad image, premature EOF and capacity rejection. QEMU x86 and ARM
Versatile/PB DTB VFS Release and Debug boots report the file-loader marker;
ordinary non-VFS x86 and ARM boots pass too. Strict Doxygen, formatting
and core-only builds pass. The native optional storage smoke is included
in the existing x86 and ARM CI jobs.
