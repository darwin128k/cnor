# 0037 — User service grants, descriptors and checked device operations

## Decision

A native service capability is not a user API. The kernel now grants each
process an immutable list of allowed operations on exact versioned service
capabilities. The optional user service layer uses the existing registry and
syscall dispatcher instead of introducing a second driver mechanism.

```text
 unprivileged user ELF
    open(grant) / invoke(handle, argument) / close(handle)
                         |
             normalized syscall dispatcher
                         |
             trusted per-process descriptor table
                  /                         \
          leased input source        leased display interface
                  |                          |
              input FIFO              checked user copy
                  |                    bounded RGB565 fill
            keypad adapter                 LCD adapter
```

The version-one syscall numbers are 0x100 (open), 0x101 (invoke) and
0x102 (close). Open accepts only an opaque grant ID assigned by the trusted
process creator. A grant binds an exact service/capability version to one
trusted operation bridge. A nonzero scalar handle pins a capability lease;
all native pointers, callbacks and intrusive lease storage remain in the
kernel. Tokens are local to the process lifetime, not globally unique
secrets, and never repeat within that lifetime. Stale tokens cannot reach a
reused slot. An ungranted process cannot open or invoke the service.
Capacity and token exhaustion return unavailable rather than allocating
unbounded memory. Closing a token releases the lease, and terminal detach
seals the table and releases any handles still open before releasing
private process pages. The existing managed process lifetime invokes this
detach hook on termination, including fault and cancellation. The current
proof exercises normal exit with a deliberately open display token.

The initial optional device bridges are deliberately small:

- Input: invoke with zero argument; return a normalized key/action packed
  into two sixteen-bit fields, unavailable for an empty queue, or the
  explicit loss sentinel. The input interface, not hardware scan codes,
  determines the values.
- Display: invoke with the address of a fixed twenty-byte user request:
  five little-endian 32-bit words for x, y, width, height and RGB565 color.
  The kernel preflights every covered page against the caller's owned
  user mappings and their actual backing frames, checks address wrap,
  then copies the request once. The trusted native copy backend verifies
  that the expected address space remains active. A separate bounded
  kernel scratch buffer contains the pixel bytes; geometry, encoding,
  color and size are checked before the provider runs. No user pointer
  is passed to the native display interface.

Neither mechanism provides arbitrary service discovery, shared surfaces,
a general raster upload, write-to-user copying, asynchronous I/O, a
window system or filesystem. Grants and native context stay trusted;
registry operations and page mappings must remain serialized during syscalls.
Input waiting in this fixture uses a nonblocking invocation and voluntary
yield, not a new blocking input syscall.

## Native proof

The board publishes existing keypad and LCD services, each with a separate
grant. It builds a real ARM926 user address space with supervisor-only
MMIO mappings and loads the independently linked user ELF. The same
C99 user application is compiled with the existing architecture-specific
syscall stubs; it contains no DB2010 register addresses or driver code.

The ELF rejects an unauthorized grant, a stale closed token, invalid input
arguments, a wrapping user address and the supervisor-only low-vector
address. It receives a real up press and release, rejects an oversized
rectangle, then sends a valid rectangle request from its private stack.
The LCD starts with the existing four-quadrant image and yellow tile; the
user application changes only the tile to magenta. It closes the input
token and deliberately exits without closing the display token. Terminal
detach releases it, both services can be withdrawn, and the program's
private pages are returned.

The external QMP observer checks both physical contact transitions and
device IRQs, eighteen column reads (initial scan plus two delivered
interrupts), and all 38,720 actual retained panel pixels. The
emulator and W810i project are not dependencies of the portable API.

## Reproduce

Use the exact model and build recipe in [Decision 0034](0034-db2010-lcd.md).
No W810i project or submodule change is needed.

```sh
cmake -S /path/to/cnor -B build-user \
  -DCMAKE_TOOLCHAIN_FILE=/path/to/cnor/cmake/toolchains/arm926.cmake \
  -DCNOR_BUILD_ARM_DB2010=ON -DBUILD_TESTING=OFF \
  -DCNOR_DB2010_USE_LCD=ON -DCNOR_DB2010_USE_KEYPAD=ON \
  -DCNOR_DB2010_USE_USER_SERVICES=ON -DCMAKE_BUILD_TYPE=Release \
  -DCNOR_DB2010_QEMU_EXECUTABLE=/path/to/qemu-system-arm
cmake --build build-user --target cnor_db2010_user_service_smoke
```

The existing independent keypad and combined LCD/keypad smoke modes
remain available without user services. With the optional user proof off,
no user service layer is linked into the bare-metal kernel.

## Verification

Twelve focused hosted tests cover grant restriction, version mismatch,
stale handles, separate process namespaces, capacity, terminal cleanup,
token exhaustion, checked cross-page reading, foreign and supervisor
mappings, wrapped address ranges, bounded rectangle requests and input
status encoding.

227/227 hosted C99 tests pass. The native user-service Release, repeated
Release and Debug boots pass, including the final negative address and
rectangle cases. Release and Debug produce identical full 38,720-pixel
QMP captures (SHA-256 of the hexadecimal capture file:
`d8d44c238112247dce2101bb398c8bbaa2ac36e3cc67105562f9edded7569f3a`).
The former combined LCD/keypad IRQ probe still reports eight IRQs,
ten events, 54 column reads and all 38,720 pixels. Headless DB2010,
ARM Versatile/PB with DTB and x86 Multiboot regression boots pass.
Doxygen, formatting and core-only builds pass; both new user-service
bare-metal images have no unresolved symbols.
