# CNOR

CNOR is an experimental, contract-driven, modular operating-system kernel written in ISO C11.

## Goal

The kernel is the source of truth for its own mechanisms. Platform-specific
implementations connect through explicit contracts. General mechanisms, useful
outside a kernel as well, belong to LH, an independent C11 library that CNOR
uses as a pinned submodule and never edits.

## Architecture

```text
Firmware / bootloader
          |
    External boot adapter
          |
    Boot contract
          |
    CNOR entry
          |
    Module lifecycle & independent mechanisms
          |
    Internal hardware adapters
          |
    Processor / board / devices
```

- A boot adapter translates its environment into one CNOR entry contract.
- Shared mechanisms must not depend on platform-specific headers.
- A module has an explicit lifecycle and dependencies; built-in and future loadable implementations must use the same contract.
- Filesystems, graphics, networking and other optional services may be absent.
- The initial target is a small, testable kernel, not a feature-complete OS.

## Independent CMake projects

The repository is a composition of independently configurable projects, not a
single global include/source tree:

```text
libs/
  lh/           original C11 LH, a pinned submodule
components/
  core/         boot, lifecycle, memory, execution, ELF32, IPC, time
  fs/           block, filesystem, VFS and portable storage providers
  dev/          resources, driver binding, display, input
  runtime/      native modules, signatures, dependencies and driver catalog
  sys/           optional file-backed bridges between these projects
  platform/     boot/hardware adapters and real board test compositions
```

Each CNOR component owns its own `include/cnor/`, source and focused
tests. CNOR links `lh_core`, the foundation of LH, and its test programs `lh_test`. Dependency edges are declared by CMake
targets; filesystem and
core have no dependency on each other. The file-backed system project
integrates them only when requested. Native adapters remain at the platform
boundary. All six projects can be configured directly; standalone tests
only register the selected project's own cases.

Fetch the submodule once before configuring:

```sh
git submodule update --init libs/lh

cmake -S components/core -B build-core
cmake --build build-core
ctest --test-dir build-core --output-on-failure

cmake -S components/fs -B build-fs
cmake --build build-fs
ctest --test-dir build-fs --output-on-failure

cmake -S . -B build-fs-only -DBUILD_TESTING=OFF -DCNOR_PROJECTS=fs
cmake --build build-fs-only
```

The root `CNOR_PROJECTS` cache list selects projects in dependency order.
The default list preserves the complete test suite and existing bare-metal
targets. An explicitly narrowed selection builds just the selected projects
and their required dependencies; the classic root build with
`BUILD_TESTING=OFF` and no native target retains its minimal core default.
See [Decision 0050](docs/decisions/0050-subprojects.md). Both native-module smoke profiles declare the
header-only device contract explicitly; see
[Decision 0051](docs/decisions/0051-native-fixture-headers.md).

### Optional Meson build

Meson is an alternative entry point for the six portable projects. Configure
from the repository root. LH has no Meson files, so Meson translates its CMake
project and needs CMake too.
CMake remains the reference build and is required for native platform smoke
targets and API documentation.

```sh
meson setup build-meson
meson compile -C build-meson
meson test -C build-meson
```

Select a subset using `-Dcnor_projects=core,fs`. Use a fresh build
directory when updating from a checkout with the former layout.

## LH

LH supplies the primitive types, byte order, CRC-32, UTF-8, alignment, checked
ranges and arithmetic, string and memory operations. CNOR builds it without its operating-system layer and never edits it.
See [Decision 0108](docs/decisions/0108-original-lh.md) and
[Decision 0109](docs/decisions/0109-common-to-lh.md). CNOR links only its foundation:
[Decision 0110](docs/decisions/0110-lh-core.md) and
[decision 0111](docs/decisions/0111-lh-components.md).

With GCC and Clang every CNOR part is compiled without standard include paths.
Only the freestanding headers of the compiler itself, such as `limits.h`, stay
visible, because LH needs them. Native builds apply the same rule to the optional
Monocypher implementation.

## Tests

Tests are C programs on `lh_test`, the test library of LH. A program lists its cases,
and CMake registers each of them with CTest. To look at one case, run the program:

```sh
build/components/fs/cnor_fs_fat_grow_tests --list
build/components/fs/cnor_fs_fat_grow_tests --trace "fs.fat32.*"
```

A new test program needs the list in C (`cnor/test/list.h`) and one `cnor_add_tests`
in the CMake file of its project. See [Decision 0125](docs/decisions/0125-lh-test.md).

The same programs run without an operating system, each as a small image in QEMU:

```sh
cmake -S . -B build-x86-tests -DCNOR_BUILD_X86_MULTIBOOT=ON
cmake --build build-x86-tests
ctest --test-dir build-x86-tests --output-on-failure

cmake -S . -B build-arm-tests -DCNOR_BUILD_ARM_VERSATILE=ON \
    -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake
cmake --build build-arm-tests
ctest --test-dir build-arm-tests --output-on-failure
```

An image runs all its cases. `CNOR_TEST_NAME` chooses some of them or lists them:

```sh
CNOR_TEST_NAME="fs.fat16.*" ctest --test-dir build-arm-tests -R fat16 -V
```

The model of the DB2010 board runs them too, with a patched QEMU. See
[Decision 0127](docs/decisions/0127-db2010-tests.md).

Another board needs its startup code, an output and a way to report the result. See
[Decision 0126](docs/decisions/0126-tests-on-a-machine.md).

## Development history

Each step should have a small reviewable commit, tests where possible, and a decision record explaining the interface and its limits. The first milestones are the boot and module contracts and a real Multiboot v1 smoke target under QEMU. Dynamic loading, complete interrupt/exception handling and graphics remain subsequent experiments. The current protected user execution is described below.

## Current milestone

The initial contract implementation and its hosted tests are documented in [Decision 0001](docs/decisions/0001-entry-and-modules.md).

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

These hosted tests exercise the portable core and the external memory-map parser. They do not prove hardware boot.

Contributor conventions: [AGENTS.md](AGENTS.md) and [Decision 0002](docs/decisions/0002-project-layout.md).

API documentation is optional and not built by default. To generate it explicitly:

```sh
cmake -S . -B build-docs -DCNOR_BUILD_DOCS=ON -DBUILD_TESTING=OFF
cmake --build build-docs --target cnor_docs
```

See [Decision 0008](docs/decisions/0008-optional-documentation.md) for the documentation component.

Portability baseline: [Decision 0108](docs/decisions/0108-original-lh.md), ISO C11.

Formatting: [Decision 0005](docs/decisions/0005-formatting.md), clang-format 19.1.7.

## First bare-metal target

The optional i386 QEMU Multiboot target executes the portable kernel entry, starts a diagnostic module and emits `CNOR: kernel entry OK` through the UART adapter. See [Decision 0006](docs/decisions/0006-multiboot.md) for reproduction and limits. It uses no hosted operating system inside the guest.

## First periodic interrupt

Independent IRQ and timer contracts are tested by a minimal i386 PIC/PIT adapter. The QEMU smoke test waits for three actual IRQ0 events before reporting `CNOR: timer IRQ OK` and exiting. See [Decision 0007](docs/decisions/0007-irq-timer.md). Neither part is required by the base kernel.

## Physical memory

The independent map and optional bounded physical page allocator validate firmware ranges, exclude live kernel and loader storage, and allocate and release physical pages. The i386 QEMU smoke target writes and reads two real guest physical pages and verifies reuse before reporting `CNOR: physical memory OK`. See [Decision 0009](docs/decisions/0009-physical-memory.md).

## Virtual memory

The optional virtual memory contract maps, unmaps and looks up pages independently of physical allocation. A legacy x86 paging backend enables hardware translation, writes through an alias, and rebinds it to a second frame while invalidating stale TLB entries. The QEMU target reports `CNOR: virtual memory OK`. See [Decision 0010](docs/decisions/0010-virtual-memory.md). The initial independent address spaces and user protection are described below; general fault recovery remains incomplete.

## Synchronous exceptions

The optional exception contract is separate from controller IRQs. The x86 backend handles a real missing-page read, a supervisor write-protection fault and a breakpoint; the policy repairs the mapping and retries the original instructions. QEMU prints `CNOR: exceptions OK`. See [Decision 0011](docs/decisions/0011-exceptions.md). Only these native exceptions are supported so far.

## Cooperative tasks

The optional round-robin scheduler is independent of CPU context switching. The native x86 task backend saves and restores separate stacks at C call boundaries. Two tasks execute in alternating order and preserve local state before completing, releasing their physical stack pages and reporting `CNOR: tasks OK`. See [Decision 0012](docs/decisions/0012-cooperative-tasks.md). This is cooperative execution, not time-sliced preemption.

## Timer-driven preemption

The independent quantum component accounts for delivered timer events. A post-acknowledgment native IRQ hook suspends a task's interrupt frame through the existing stack switch. Two tasks which never call yield complete peer-dependent work, with actual PIT interrupts on distinct task stacks, before reporting `CNOR: preemption OK`. See [Decision 0013](docs/decisions/0013-preemptive-tasks.md). This is an initial single-CPU supervisor-mode mechanism, not protected user processes.

## Event wait and wake

A sticky binary event remembers an early notification or wakes one registered task. The scheduler skips waiting tasks and distinguishes all-blocked from all-finished. QEMU verifies a peer wake and an actual timer IRQ waking an idle CPU from HLT before reporting `CNOR: wait/wake OK`. See [Decision 0014](docs/decisions/0014-event-wait.md). Cancellation and SMP synchronization remain separate future work.

## Logical deadlines and timed sleep

The optional deadline queue orders one-shot logical tick notifications, and the independent sleep composition turns expiration into a task-specific sticky event. The QEMU target sleeps two tasks for distinct numbers of actual PIT ticks, verifies their expiration, and reports `CNOR: timed sleep OK`. See [Decision 0015](docs/decisions/0015-timed-sleep.md). No wall-clock guarantee or SMP synchronization is implied.

## Console input

The optional console reader is the counterpart of the diagnostic writer: a
nonblocking read of the bytes that have arrived. A bounded queue stands between
the serial interrupt and its reader and marks the place where bytes were lost.
On x86 and ARM a task sleeps until UART interrupts bring it a line from the
host, and the targets report `console input OK`.
See [Decision 0112](docs/decisions/0112-console-input.md).

## Second architecture: ARM926

The Versatile/PB direct ELF target reuses the unchanged portable kernel, boot map, lifecycle, physical allocator, IRQ, timer and deadline components with ARMv5TEJ startup and PL011/SP804/PL190 adapters. It writes and reads guest RAM and receives three actual IRQs before reporting `CNOR ARM: smoke OK`. See [Decision 0016](docs/decisions/0016-arm-versatile.md). ARM virtual memory and data-abort recovery now use the same portable contracts (see below). This board is a staging target, not a W810i emulator.

## Optional smoke and formatting targets

The QEMU smoke tests use CMake only; no Python interpreter is needed by the project. Build the appropriate configured target with `cmake --build build-x86 --target cnor_x86_smoke` or `cmake --build build-arm --target cnor_arm_smoke`. The formatter is checked with `cmake -P tools/check-format.cmake`. See [Decision 0017](docs/decisions/0017-cmake-smoke.md).

## Shared stackful execution on x86 and ARM

The optional `cnor_stack_task` lifecycle reuses the same portable implementation with architecture-specific native prepare/switch operations. Both CPUs run the same physical-stack round-robin probe; ARM reports `CNOR ARM: tasks OK`, and x86 keeps its existing preemption, wait and timed-sleep checks. See [Decision 0018](docs/decisions/0018-shared-stack-context.md). ARM preemption now uses the shared policy described below.

## Shared hardware preemption

Both ARM926 and x86 run the same non-yielding rendezvous probe through `cnor_preempt`, the same quantum and scheduler and separate IRQ-mask and stack backends. ARM moves its saved IRQ continuation to the interrupted supervisor stack before invoking the post-EOI hook, yielding real `CNOR ARM: preemption OK`. See [Decision 0019](docs/decisions/0019-shared-preemption.md). ARM event waits and timed sleep now use the same common runtime probes described below.

## Shared idle, event waits and timed sleep

Both QEMU targets now use the same task, preemption, wait/wake and timed sleep probes, with a board-specific runtime binding. The native idle contract preserves IRQ masking; x86 uses STI/HLT/CLI and ARM926 uses CP15 WFI before pending IRQ delivery. A deliberate already-pending ARM IRQ and the common idle/wake and two-deadline tests pass. See [Decision 0020](docs/decisions/0020-shared-idle-wait.md). No portable kernel code changed.

## Shared MMU and page-fault probes

Both x86 and ARM926 now run the same virtual alias and missing-page/protected-write probes. ARM uses native coarse page tables, checks supervisor permissions and resumes the original instructions from a dedicated abort stack. Four real ARM data aborts and matching exception returns are verified, without guessing read/write direction where the hardware cannot report it. See [Decision 0021](docs/decisions/0021-arm-mmu-exceptions.md). This milestone introduced supervisor-mode recovery; later milestones add independent user spaces.

## Independent address spaces

The optional `cnor_memory_space` selector switches independent native page-table roots without disabling translation between them. The same virtual address in two spaces retains different physical data on ARM926 and x86. User-readable mappings are explicit; shared kernel mappings remain supervisor-only. See [Decision 0022](docs/decisions/0022-address-spaces.md). This is the foundation for isolated processes.

## Protected user execution, system calls and IPC

The optional `cnor_process`, `cnor_syscall` and `cnor_ipc` mechanisms now run protected user-mode images on both x86 and ARM926. Two private spaces exchange scalar messages through native system-call traps; attempts to read/execute the kernel, overwrite read-only code or read another process's unmapped private frame terminate only the offending session. See [Decision 0023](docs/decisions/0023-user-execution-ipc.md). This milestone introduced serialized user execution and nonblocking messages; subsequent cooperative scheduling and blocking availability are described below.


## Scheduled user continuations and blocking IPC

The optional `cnor_process_task` composition runs user intervals with the same round-robin scheduler as supervisor tasks. Native user register frames live in caller-owned storage, across address-space switches. The optional IPC channel composes a bounded mailbox with a scheduler event: a receiver waits without spinning, and a successful send wakes it. Both QEMU targets verify an actual blocking user syscall, a peer send, a voluntary yield and resumed private registers, flags and stack. See [Decision 0024](docs/decisions/0024-user-continuations.md). This milestone introduced cooperative user scheduling; hardware preemption is described below.


## Timer-driven user preemption

The optional `cnor_process_preempt` composition reuses the same round-robin policy and logical quantum as supervisor tasks. Native user IRQ paths acknowledge the timer, preserve the complete integer continuation on trusted storage, and return to the scheduler without suspending a shared interrupt stack. Both x86 and ARM926 run two non-yielding user processes in private address spaces. The only intentional shared mapping is a rendezvous page; neither process can finish without hardware timer switches. See [Decision 0025](docs/decisions/0025-user-preemption.md). Single CPU and controlled integer fixtures only; this is not yet a full general-purpose process loader or security boundary.

## Third board: W810i / DB2010

The optional DB2010 target boots a new CNOR image in the W810i model's 16 MiB
external RAM, with no Sony Ericsson firmware, flash image or Boot ROM. The
existing ARM context switch, portable allocator, module lifecycle, IRQ, timer,
scheduler, preemption, wait/wake and sleep tests run unchanged. Only the board
handoff, TIMER1 and cascaded interrupt adapters are new. Build and reproduce
the emulator test using [Decision 0026](docs/decisions/0026-db2010.md).

## DB2010 native MMU and protected processes

On the separate [W810i CNOR model branch](https://github.com/darwin128k/w810i/tree/cnor),
an explicitly selected firmware-free native ARM926 MMU profile allows CNOR to
own its directory and coarse tables. Both ARM boards use the same common native
memory probes: alias remapping, four recoverable supervisor data aborts,
independent address spaces, protected user execution, blocking IPC and
timer-driven user preemption. See [Decision 0027](docs/decisions/0027-db2010-mmu.md)
for the current emulator build and verification steps. The original model's
firmware section-table restrictions remain intact.

This is a proof on the emulated board, **not** a firmware ready to flash onto a
physical phone. LCD and keypad are independently selectable DB2010 services.

## Static ELF32 loading and managed process lifetime

The optional ELF32 reader, private page-set owner, executable loader and
managed process instance compose with the existing physical allocator,
virtual mapping, syscall and scheduling mechanisms. An executable is bytes,
not a filesystem dependency. The loader selects the target machine
explicitly, validates every loadable segment, initializes code and data,
zeros BSS and creates a separate guarded stack. Terminal execution removes
private mappings before releasing the corresponding physical frames, with
retryable cleanup and an optional native-storage return callback.

All three bare-metal targets now build a separate freestanding C11 ELF
executable, load two private instances, preempt them through the timer,
observe a normal exit and a genuine user protection fault, then reacquire
every released frame. See [Decision 0028](docs/decisions/0028-elf32-process-lifetime.md).
The supported ELF subset is static ELF32 little-endian ET_EXEC; arbitrary
untrusted binaries, dynamic linking and asynchronous termination of a running process remain future work.

## Cancellable processes and notification teardown

The scheduler can cancel a ready or waiting registration between intervals,
remove terminal slots and preserve round-robin order. Managed process
cancellation first detaches the scheduler's continuation, then closes owned
IPC channels and cancels outstanding private deadlines through an explicit
retryable notification cleanup contract. Private mappings and native
resources are returned only after that succeeds. Late notifications cannot
restore the cancelled registration.

The shared native ELF probe cancels a real mailbox waiter, a sleeping process
and a voluntarily suspended process, reuses their scheduler slots and
physical pages, and runs an unrelated replacement executable. All three
board targets require the `process cancellation OK` marker. See
[Decision 0029](docs/decisions/0029-process-cancellation.md).

## Optional display and key input
The device component is named `dev`; it owns the `cnor/dev/`
include namespace and `cnor_dev_*` symbols and build targets. The
root device descriptor is `cnor_dev_t` in `cnor/dev.h`. The external
capability strings and wire values are unchanged. See
[Decision 0088](docs/decisions/0088-dev-component-namespace.md).


`cnor_dev_display` validates synchronous rectangular pixel transfers independently
of any graphics engine or native display transport. `cnor_dev_input` queues normalized
key transitions with explicit overflow recovery. Both remain optional, with
no dependency on device discovery or Device Tree. A future board adapter
can bind the same contracts from static data, DTB or other discovery.
See [Decision 0030](docs/decisions/0030-device-contracts.md).

## Optional resource descriptions and driver binding

`cnor_dev_resource`, `cnor_dev` and `cnor_dev_binding` describe named
hardware resources, select the unique driver matching the most specific
compatible string, and track explicit activation and teardown. Versatile/PB
now starts its native SP804 timer from a static device description rather
than hard-coding the timer resource values in the connection logic.
The same description can later originate from a Device Tree adapter without
changing the driver contract. See [Decision 0031](docs/decisions/0031-device-binding.md).

## Optional service tree and capability leases

`cnor_service` provides a common native contract for published services:
stable identity, provider relationship, dependencies and exact versioned
capabilities. A live client lease or dependent service prevents withdrawal.
The Versatile/PB probe publishes its hardware-backed logical clock and
acquires a typed `cnor.time.source` interface, verifies a real IRQ advances
its counter, then releases and withdraws it safely.
See [Decision 0032](docs/decisions/0032-service-tree.md).

## Optional Device Tree adapter

The freestanding FDT reader validates a bounded version-17 blob and exposes
direct node/property queries. With `CNOR_VERSATILE_USE_DTB=ON`, the ARM
Versatile/PB target compiles the board's DTS using dtc, embeds the resulting
DTB and normalizes its timer resources to the existing device contract.
The identical SP804 driver and native time service run with either source.
Default builds require no dtc and the kernel does not require Device Tree.
See [Decision 0033](docs/decisions/0033-device-tree.md).

## Optional W810i LCD service

The firmware-free DB2010 target can bind a native W810i PIO LCD provider
through the existing resource, driver, service and display contracts.
With `CNOR_DB2010_USE_LCD=ON`, the separate `cnor_db2010_lcd_smoke` target
verifies every pixel of the retained 176x220 panel via QMP. The native
driver remains independent from UI and DMA. The headless image is still
the default. Build the matching W810i CNOR model as described in
[Decision 0034](docs/decisions/0034-db2010-lcd.md).


## Optional W810i keypad input service

The W810 keypad adapter reads its existing modeled 16-bit contact matrix
on hardware interrupts and normalizes supported navigation, numeric and soft keys. Consumers
acquire the board-independent `cnor.input.source` interface and poll
normalized events without knowing register addresses, scan codes or queue
internals. The keypad needs no LCD, UI, filesystem or firmware. Enable
`CNOR_DB2010_USE_KEYPAD=ON` and run `cnor_db2010_keypad_smoke` with the
matching DB2010 model; if LCD is enabled as well, the LCD smoke target
verifies both. TIMER1 and the keypad use independent controller routes;
consumers wait for IRQs and drain the queue, not continuously scan the matrix.
See [Decision 0035](docs/decisions/0035-db2010-keypad.md) for the initial
provider and [Decision 0036](docs/decisions/0036-db2010-keypad-irq.md)
for interrupt-driven input.

## Optional user service API

A process can open only explicitly assigned grants, invoke one typed
operation through an opaque process-local handle, and close it. Native
capability leases remain in the kernel; terminal detach revokes every
remaining handle before private memory is released. The initial user device
operations read a normalized key event and submit a bounded RGB565 rectangle
using a checked, fixed-size user memory request. No UI, filesystem, native
interface pointer or hardware address is exposed.

The optional DB2010 user-service smoke loads the separate C11 ELF in an
ARM user address space; injecting a physical up-key press and release via
QMP causes the process to change the LCD rectangle to magenta. With
`CNOR_DB2010_USE_LCD=ON`, `CNOR_DB2010_USE_KEYPAD=ON` and
`CNOR_DB2010_USE_USER_SERVICES=ON`, run
`cnor_db2010_user_service_smoke`. See
[Decision 0037](docs/decisions/0037-user-service-api.md).

## Optional input readiness and blocking user wait

The nonblocking input source remains version one. Providers can additionally
publish `cnor.input.notification` with a nonconsuming readiness query and an
exclusive notification subscription. The optional scheduler binding turns
this into a sticky event. The user API adds `WAIT` on a handle only when
the trusted grant explicitly authorizes waiting. The native ELF fixture now
blocks until key IRQs instead of yielding in an input polling loop; it also
cancels a first blocked instance before starting the replacement.
See [Decision 0038](docs/decisions/0038-user-input-wait.md).

## Optional block devices and VFS

The independent block interface validates logical geometry, ranges and byte
buffers; a byte adapter preserves adjacent sector contents during partial
writes. The RAM-disk provider works over caller-owned memory. The VFS mounts
independent filesystem providers at explicit names and tracks native open
files, access, cursors and unmount lifetime without knowing their medium.

A minimal fixed-extent filesystem connects the two contracts. Metadata is
volatile and pre-provisioned; this is not yet a persistent disk format.
The optional `CNOR_QEMU_USE_VFS=ON` smoke path writes the separately
linked ELF to `/ram/bin/probe.elf` and loads it through VFS on x86 or ARM,
using the existing ELF loader. Normal core-only builds still omit storage
and VFS. See [Decision 0039](docs/decisions/0039-block-vfs.md).

## Optional user file descriptors
The optional system integration component is named `sys`.
Its file-backed process, module, device catalog and user-file bridges
own the `cnor/sys/` namespace and `cnor_sys_*` target and C symbols.
They consume core, FS, dev and runtime contracts without renaming them.
See [Decision 0089](docs/decisions/0089-sys-component-namespace.md).


A process can open files only by its explicit canonical-path access grants.
The separate user file namespace exposes `open/read/write/seek/size/close`
as scalar system calls. Every transfer uses bounded kernel scratch and
preflighted private user mappings; copy-to-user additionally requires
user write permission. Native VFS handles and kernel pointers remain in
the kernel, and terminal detach seals the namespace and closes live
files. The native `CNOR_QEMU_USE_VFS=ON` fixture executes the same
unprivileged file round trip on x86 and ARM. See
[Decision 0040](docs/decisions/0040-user-file-api.md).

## Optional program launch

A process can run other programs from files, wait until they end and read
their exit codes, but only for the exact paths that it was granted. Each grant
also fixes what the new process may do itself; nothing is inherited. The system
call only records a request. The kernel loop creates and removes processes
between scheduler intervals, and cancels the children of an ended process.
With `CNOR_QEMU_USE_VFS=ON` the x86 and ARM targets start a first program that
runs others and report `program launch OK`. See
[Decision 0113](docs/decisions/0113-program-launch.md).

## Optional command shell

With `CNOR_QEMU_USE_SHELL=ON` the kernel ends its self-tests by starting a
command shell, an ordinary unprivileged program. It lists directories, prints
files and runs other programs with an argument, each only as far as the kernel
permits. To talk to it from a terminal:

```sh
cmake -S . -B build-shell -DCNOR_BUILD_X86_MULTIBOOT=ON -DBUILD_TESTING=OFF \
    -DCMAKE_BUILD_TYPE=Release -DCNOR_QEMU_USE_VFS=ON -DCNOR_QEMU_USE_SHELL=ON
cmake --build build-shell --target cnor_x86_shell
```

`help` lists the commands and `exit` ends QEMU. For ARM Versatile add the
toolchain file, select `CNOR_BUILD_ARM_VERSATILE` and use `cnor_arm_shell`. The
usual smoke targets run a scripted session and check the answers. The files
under `/boot` belong to the kernel image and are read-only. `date` prints the time of
the real-time clock. See
[Decision 0114](docs/decisions/0114-command-shell.md) and
[Decision 0121](docs/decisions/0121-dates-for-programs.md).

Add `CNOR_QEMU_USE_DISK=ON` for a disk at `/disk` that keeps its files between
two runs. `write` replaces a file by one line, `append` adds one, `mkdir` creates a
directory, `mv` renames or moves a file or a directory, `cp` copies a file, and `rm` removes a
file or an empty directory. A path with spaces is put in quotation marks. `ls` shows when
each of them was last changed.
The disk is an image next to the kernel, `<kernel>.elf.disk.img`; it is created once
and kept. QEMU presents it as an IDE disk on x86 and as an SD card on ARM. Its files and
directories are dated with the real-time clock of the board. The option needs dosfstools,
e2fsprogs and mtools. See [Decision 0116](docs/decisions/0116-native-disks.md),
[Decision 0120](docs/decisions/0120-real-time-clock.md) and
[Decision 0122](docs/decisions/0122-copying-files.md).

The disk may also hold an ext2 volume, which the shell can only read.
`cnor_x86_shell_ext2` and `cnor_arm_shell_ext2` start the same kernel with such a disk,
`<kernel>.elf.ext2.img`. See [Decision 0124](docs/decisions/0124-ext2-disks.md).

## Optional FAT16 and FAT32 filesystem providers

`cnor_fs_fat16` and `cnor_fs_fat32` implement the same `cnor_fs_t` contract
as the extent provider. Both reuse the independent `cnor_fs_fat` mechanism
for checked geometry, chains, directory lookup and file reads through
`cnor_fs_block_t`. They support fixed and cluster-based roots, fragmented
files and VFAT long names using UTF-8 paths, including UTF-16 surrogate
pairs. ASCII names compare without case sensitivity; non-ASCII units
compare exactly. Invalid long records do not become aliases.

The default providers remain read-only and need no heap, OS, board or native
storage driver. The caller supplies partition bounds, transfer scratch and open
slots. The optional `cnor_fs_fat_write` target exposes `cnor_fs_fat_write_init` for
fixed-length overwrites of regular files on an exclusively owned, independently
consistency-checked volume. It requires a writable block provider with flush
and block-aligned volume bounds. It checks the exact allocation chain
before the first write to an opened or resized file, honors read-only attributes
and rejects extension beyond EOF. It does not allocate clusters, alter metadata or
repair corrupt filesystems. I/O failures can leave partial changes. See [Decision 0055](docs/decisions/0055-fat-overwrite.md).

Six further optional targets let such a volume change its files:
`cnor_fs_fat_resize` extends and shortens them, `cnor_fs_fat_create` creates empty
files and `cnor_fs_fat_mkdir` directories, `cnor_fs_fat_rename` renames and moves both,
and `cnor_fs_fat_remove` removes files and empty directories. `cnor_fs_fat_stamp` dates
these changes with a clock that the caller supplies as `cnor_fs_clock_t`. See
[Decision 0115](docs/decisions/0115-growing-fat-files.md),
[Decision 0117](docs/decisions/0117-fat-removal-and-directories.md),
[Decision 0118](docs/decisions/0118-fat-renaming.md),
[Decision 0119](docs/decisions/0119-fat-long-names.md) for long names and
[Decision 0120](docs/decisions/0120-real-time-clock.md) for dates.

The optional `CNOR_TEST_FAT16_IMAGE=ON` and `CNOR_TEST_FAT32_IMAGE=ON`
tests read independent images generated by dosfstools/mtools, overwrite an
existing file, remount, and independently verify the modified image with
`fsck.fat -n` and `mcopy`. Add `CNOR_QEMU_USE_FAT16=ON` or
`CNOR_QEMU_USE_FAT32=ON` to an existing VFS smoke build to execute its
separately linked ELF through the read-only provider. The FAT32 smoke deliberately
opens a long directory and filename. Only these opt-in tests require FAT tools
on the build host; the kernel and default hosted builds do not require them.
See [Decision 0042](docs/decisions/0042-fat32.md).

## Optional Memory Stick PRO and MBR discovery

`cnor_fs_mstick_pro` implements read-only Memory Stick PRO storage over a
replaceable synchronous TPC transport. Its native block geometry comes
from the card's system information attribute, not a configured filesystem.
`cnor_fs_mbr` independently validates primary partitions on a logical block
provider. The W810 DB2010 adapter binds the modeled host FIFO and GPIO
resources, detects and powers the card, and exposes `cnor.block` without
any knowledge of FAT or VFS.

Use `-DCNOR_QEMU_USE_VFS=ON -DCNOR_DB2010_USE_MSTICK=ON` with the native
DB2010 build to exercise a separate 65 MiB partitioned card image.
It is produced by independent host tools (mkfs.fat, mtools, sfdisk,
truncate, dd), not embedded in the guest RAM. The image contains the ELF
under a long FAT32 path. With no display/keypad options, run
`cnor_db2010_mstick_smoke`; the existing combined LCD/keypad/user-service
target also works. `cnor_db2010_mstick_negative` checks empty-slot and
damaged-MBR rejection. The model's stopped snapshot and image checksum
verify genuine read activity, zero writes and released card power.

The filesystem component owns the `cnor/fs/` include namespace and
`cnor_fs_*` target and C symbol prefixes. The provider root remains
`cnor/fs.h` and `cnor_fs_t`; all block, VFS and storage-adapter
contracts are isolated beneath it. See [Decision 0087](docs/decisions/0087-fs-component-namespace.md).

No new filesystem dependency enters the core; the transport is polling
and read-only. Physical phone operation, DMA, card hotplug, USB Mass
Storage, and raw NAND/NOR flash drivers are not verified here.
See [Decision 0043](docs/decisions/0043-mstick.md).

## Optional runtime modules and native image loading

`cnor_module_runtime` activates both built-in and dynamically loaded
descriptors through the same `cnor_module_t` lifecycle. It reuses the
service registry for explicit dependencies and leases; a module cannot
be stopped while a dependent or live lease remains.

`cnor_module_image` validates a pointer-free native container,
compatible machine and module ABI, then uses a replaceable executable
staging backend. The optional `cnor_sys_module_image_file` reads a bounded
trusted module from any VFS provider. The file and the mount are not
retained by the active module. Version one accepts position-independent,
import-free code only: no arbitrary ELF relocation, external symbol
resolution or signature verification. It is privileged trusted code,
not an untrusted extension sandbox.

Enable `CNOR_QEMU_USE_DYNAMIC_MODULE=ON` on x86 or ARM Versatile to
execute an independently built C11 module from a temporary RAM-backed
file. On the DB2010 card build use `CNOR_DB2010_USE_DYNAMIC_MODULE=ON`
to read the module from the separate FAT32 Memory Stick itself. The
original version-one smoke used flat executable memory and instruction
synchronization; the current protected composition is described below.
See [Decision 0044](docs/decisions/0044-runtime-modules.md).

Runtime modules can also declare exact-version service imports and exports.
Built-in and file-loaded modules use the same binding plan and service
registry. The version-two native manifest contains provider IDs, contract
names and versions, not pointers. Imports pin providers until consumer
shutdown; incompatible or missing capabilities prevent activation.
The original unbound version-one loader remains available.
See [Decision 0045](docs/decisions/0045-module-bindings.md).


The optional `cnor_module_arena` now separates code staging and sealing
through an explicit protection-strength backend. Native legacy x86 and
ARM926 (including DB2010) enforce supervisor read-only executable code
and verify a real rejected write without changing the mapping. They
cannot provide NX/XN and reject a strict W^X requirement. A separate
Linux x86-64 host test (`CNOR_TEST_HOST_WX=ON`) verifies real RW/NX
and RX transitions. No MMU or hosted operating system is required by
the portable arena or base kernel.
See [Decision 0046](docs/decisions/0046-module-code-protection.md).

The optional authenticated loader verifies an entire signed envelope
before the ordinary native loader can stage executable code. An
explicit verifier and trusted key policy are mandatory; unsigned or
modified files cannot fall back to trusted loading. The independent
standard Ed25519 adapter consumes a pinned external Monocypher 4.0.3
checkout only when `CNOR_MONOCYPHER_SOURCE_DIR` is explicitly supplied.
The base kernel has no cryptographic dependency. Enable
`CNOR_QEMU_USE_SIGNED_MODULE=ON` together with the existing native
dynamic module profile for the OpenSSL-signed ephemeral test fixture.
See [Decision 0047](docs/decisions/0047-signed-modules.md).

The optional `cnor_device_catalog` selects a runtime driver from trusted
entries by the device's ordered `compatible` strings. Each rule owns the
allowed module identity, signing key and native binding plan. It authenticates
the complete image before staging and leases the exact `cnor.device.driver`
capability through device removal. The source interface is independent
of VFS; `cnor_sys_dev_catalog_file` is an optional complete-file adapter.
Built-in drivers and the core do not require a catalog, filesystem or
cryptographic implementation. See [Decision 0048](docs/decisions/0048-driver-catalog.md).

The optional `cnor_module_resolver` validates a trusted reachable module
graph before activation, follows both plain dependencies and exact-version
service imports, and activates only missing prerequisites in topological order.
Already active providers are leased, not restarted or owned. Signed native
images must match the selected graph declarations before staging. The
resolved device catalog uses the same ordinary runtime and driver lifecycle;
failure unwinds newly activated modules in reverse order. See
[Decision 0049](docs/decisions/0049-runtime-dependencies.md).

The native dynamic-module smoke also checks all four managed resource
leases together. Actual callbacks in the loaded image execute, unload is
refused while any resource is pinned, and the same executable arena is
reused for a second load with cancelled work. The isolated test dispatchers
are synthetic; module code execution and page protection are native.
See [Decision 0140](docs/decisions/0140-module-resource-lifecycle.md).

The optional native module smoke also exercises actual IRQs on x86 and
ARM Versatile/PB, using the existing timer and IRQ leases
([Decision 0141](docs/decisions/0141-module-hardware-irq.md)). A separately
loaded module task runs on its own native stack, resumes with preserved
local state, or is cancelled before the module lease is released. The
ordinary unload path rejects both a live and a detached but not yet
retired continuation. See
[Decision 0142](docs/decisions/0142-module-native-stack.md).

### Optional NOR and XIP proof

The `cnor_dev_flash_nor` and `cnor_dev_xip` device targets are independent: read-only
NOR access is not equivalent to permission to execute mapped bytes.
The `cnor_flash_nor_mapped` platform adapter reads an already mapped array
without any program or erase operations. The independent ARM926 Versatile/PB
XIP composition boots the existing minimal kernel entry from a synthetic,
read-only QEMU pflash image, with mutable data and stack in RAM.

```sh
cmake -S . -B build-arm-xip -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/arm926.cmake \
    -DCNOR_BUILD_ARM_VERSATILE_XIP=ON -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-arm-xip --target cnor_arm_versatile_xip_smoke
```

See [decision 0071](docs/decisions/0071-nor-xip.md) for proof boundaries and
negative-control details. This does not claim XIP support on physical W810i hardware.
