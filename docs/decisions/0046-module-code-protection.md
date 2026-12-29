# 0046 — Explicit protection policy for executable module arenas

## Decision

Executable storage is a backend responsibility, not an assumption
about a CPU or a mandatory subsystem of the module loader. The existing
native image stage/release contract remains unchanged. The optional
`cnor_module_arena` mechanism handles the lifetime of an exclusive,
caller-reserved region without an allocator or an operating system:

```text
                explicit minimum policy
                         |
             backend capability validation
                         |
            writable staging / clear padding
                         |
      copy complete payload -> synchronize -> seal
                         |
         publish callbacks / start / active / stop
                         |
       drain leases -> revoke seal -> wipe -> synchronize
```

A backend declares one of three protection strengths:

- FLAT: no hardware write or execution restrictions.
- READ_ONLY: executable code cannot be written through any live
  mapping after sealing. Writable staging may still execute.
- WX: writable mode is non-executable and executable mode is
  non-writable, enforced by the platform.

The caller supplies the minimum acceptable guarantee. Initialization
rejects insufficient protection before altering the reserved region.
The arena never publishes callbacks; the image backend only makes
them available once staging and sealing succeed. The protection
transition must be atomic on failure. A failed seal clears the failed
payload in writable mode; a failed teardown transition retains sealed
ownership and is retryable. The caller must not reinitialize a sealed
arena or copy its ownership state. Source and destination cannot overlap.

Importantly, this is a code-memory lifecycle for **trusted** modules.
It is not isolation from hostile privileged kernel code, which could
modify page tables or disable the MMU.

## Real legacy MMU backend

The current x86 adapter explicitly uses legacy non-PAE 32-bit paging,
which has no hardware NX permission. ARM926 uses ARMv5 small-page
access permission fields and likewise has no XN permission. These
profiles cannot truthfully claim hardware W^X. They can enforce
supervisor write protection on a sealed page. A strict WX request is
therefore rejected on both, including DB2010/W810i.

The native smoke composition uses an exclusive supervisor identity
address space containing the kernel, stack and page-table storage.
The code arena is one dedicated aligned 4 KiB page. ARM maps its low
vectors; DB2010 additionally maps only the two card/GPIO register
pages required by the source mount. These compositions create no
second writable alias of the code arena. The existing paging adapters
change the permission of an already active supervisor identity page
in place and invalidate the affected translation. x86 checks the
CR0 paging and write-protect bits; ARM uses the existing client-domain
permission configuration with caches disabled. Instruction synchronization
remains native and is performed after writing and clearing code.

The module starts under the read-only mapping, retains that mapping
through file close/unmount and the whole service-lease lifetime, and
switches back to writable only after all callbacks have stopped. The
isolated smoke address space is deactivated only after teardown;
an unexpected retained sealed arena causes a failed/halted smoke run,
rather than disabling protection on live code. Flat mode remains an
explicit backend choice for a platform without a suitable MMU.

## Controlled real protection fault

Before publishing the staged module callbacks, the native test performs
a single supervisor byte store to the first code byte, deliberately
using a different value. In both architectures the CPU raises a
real protection fault. The exception dispatcher can now arm one
exact supervisor protection recovery: expected fault address, exact
native instruction address, and explicitly supplied continuation
address. The normal policy must approve the matching event. Incorrect
address, instruction, access or user-mode events cannot take the
recovery. ARM926 reports an unknown data access direction; the known
assembly store and exact abort PC identify the attempted write.

The architecture entry restores the saved PC to the specified
continuation instead of guessing instruction length or repairing
the mapping to writable. The original code byte and read-only
translation are checked after recovery; the module then executes its
existing imported callback and exports its service result. The ordinary
missing-page retry and process-fault behavior is unchanged.

Required smoke marker: `module code write protection OK`.
The previous `dynamic module load and unload OK` marker is still
required. Neither marker is emitted until the complete proof succeeds.

## Strict W^X on a capable host

An independent optional Linux x86-64 hosted test uses one anonymous
page and real `mprotect` transitions between RW/NX and RX. A child
attempts to execute known fixture bytes during writable staging and
must receive a protection signal. The sealed fixture executes and
returns 42; another child attempts a write and must fail. After
release the page is cleared and execution is again denied in writable
mode. No Linux-specific call is linked into the portable arena or
bare-metal kernel.

Enable the hosted proof using `CNOR_TEST_HOST_WX=ON`; it is separate
from the ordinary cross-platform C99 tests. Linux x64 CI runs it
explicitly. A genuine bare-metal strict WX backend will need a
different native permission implementation, for example x86 PAE/NX
or an ARM architecture with XN. Legacy profiles remain supported
without disguising their weaker guarantee.

## Verification

Six focused hosted arena cases cover protection strength, initialization
failure, bounds/overlap, failed seal cleanup, lifecycle and retryable
release, including refusal to reinitialize live code. The additional
exception recovery test verifies exact matching, user and read fault
rejection, one-shot consumption, normal retry and policy refusal.
The optional hosted strict WX proof verifies both permission directions
on a real Linux x86-64 mapping.

All 338 local tests pass: 335 ordinary C99 cases, two independent FAT
image tests and one hosted Linux WX test. The 31 arena, runtime module
and exception cases pass ASan and UBSan (leak detection disabled in the
restricted runner). Doxygen, formatting and default core-only build
pass.

Actual native x86 and ARM Versatile/PB Release and Debug pass the new
protection fault and all previous task, IPC, MMU, FAT32 and user-file
proofs. The DB2010/W810i full card, LCD, keypad and protected user
service Release and Debug compositions pass with the sealed module.
They report 6,430/6,440 and 7,105/7,115 card sectors/commands,
respectively, zero writes and unchanged images. Both runs still
verify two keypad IRQs, eighteen column reads and all 38,720 exact
panel pixels. These are emulator results, not physical phone tests.
