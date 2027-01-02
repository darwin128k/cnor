# 0137: Pin module-owned periodic timer listeners

The timer contract programs and stops a periodic source and dispatches a
listener without knowing its owner. A module that supplied a listener could
otherwise be unloaded while the timer still holds a callable address.

The independent timer gains an exact stop operation, `cnor_timer_stop_exact`.
It matches both listener and context before stopping; the ordinary raw
timer API remains available to resident compositions. No runtime dependency
enters core and no timer state layout changes.

The optional runtime target `cnor_module_timer` acquires an ordinary
active-module service lease before programming the source. It installs a
resident trampoline that calls the module listener. The trampoline and
backend transitions reject reentrant managed stop; copying the binding
cannot release the original's lease. An occupied timer cannot be replaced.
A failed program releases its provisional lease or retains it for retry if
release fails.

Stop requires the exact registration and successful backend stop before
releasing the lease. A mismatched registration leaves the other listener
alone and retains the lease. A detached binding with a failed lease release
can retry without stopping the timer a second time. No separate reference
counter or ownership model is introduced: the service lease uses
LH's reference set.

The caller supplies stable storage, keeps the timer and backend alive,
masks and drains deliveries, and serializes runtime and timer operations.
The backend must not reenter timer mutation; a failed program leaves its
source inactive under the existing contract. This bridge does not install
hardware IRQs, manage arbitrary raw callback pointers, synchronize SMP or
own software deadlines, tasks or DMA. Untracked module work still requires
explicit lifetime ownership and quiescence. No changes to LH, CNM format,
boot protocol or W810i firmware.

## Verification

- Hosted Linux Release: 586/586; standalone runtime Debug: 53/53.
- Five new managed timer cases cover active ownership, copied/reentrant
  detach, occupied or failed programming, rollback retry, mismatch and
  retry after successful stop. The core timer has an exact-stop case.
- A signed resolver staging fixture proves that unload stays busy with no
  image release while the timer is live, then releases the graph normally
  after exact stop. It uses a synthetic backend and listener; it is not
  execution of a staged callback from a physical timer.
- ARM926 Versatile/PB and x86 QEMU native suites: 72/72 each. W810i DB2010 enabled images
  build (72 registered, three FAT32 images disabled); no DB2010 run or
  physical flash operations.
- Doxygen, clang-format and namespace checks pass. The Meson targets mirror
  CMake; local verification uses CMake.
