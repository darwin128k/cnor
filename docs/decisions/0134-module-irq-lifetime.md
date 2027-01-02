# 0134: Pin dynamically owned interrupt callbacks

The existing module runtime refuses shutdown while a dependent module or
service lease is live. Native image release happens only after a successful
runtime stop, and a failed release preserves the staged image for retry.
However, the independent IRQ dispatcher registers a raw handler and context;
it does not know which module owns either and cannot itself prevent unload.

Keep the IRQ dispatcher independent. Add an exact-match detach operation
(`cnor_irq_unbind_exact`) that checks both handler and context. Existing raw
bind and unbind remain available to resident hardware compositions.

The optional runtime target `cnor_module_irq` composes IRQ registration with
the existing active-module lease. A stable caller-owned binding takes a lease
before it installs a resident trampoline. The trampoline marks the dynamic
extent of the module callback, rejecting an attempt to detach while it is
executing. A copied binding cannot detach the original. Failed registration
releases its provisional lease; if release itself fails, the binding retains
ownership for retry.

Detach removes only the exact trampoline registration, then releases the
lease. An unexpected replacement leaves the lease held rather than removing
the other owner's handler. A failed lease release after detach is retryable
without registering the callback again. While the lease is held, either a
direct module stop or a resolver unload returns CNOR_BUSY before code release.

The caller, not the bridge, masks the controller's deliveries, drains
in-flight use and serializes runtime and dispatcher operations. The managed
registration is installed after successful activation from resident management
context and must be detached before asking to unload. No architecture-specific
masking, allocation, concurrent SMP reclamation or arbitrary pointer ownership
inference is implemented. Other module-owned tasks, timer callbacks, DMA and
external interfaces still require their own explicit lifetime leases and
quiescence; a trusted native module must synchronously clean up its own partial
start and untracked work before returning from stop. Do not treat this adapter
as a sandbox or as proof that an arbitrary native module can safely be unloaded.

## Verification

- Linux Release: all 575 hosted cases pass. Four new bridge cases cover active
  module pinning, copied/reentrant detach, failed registration rollback,
  replacement mismatch and retry of a failed lease release.
- The existing core IRQ unbind test now checks exact handler and context.
  A new signed resolver fixture stages a module, attaches its IRQ handler,
  observes CNOR_BUSY with no code release, delivers the callback, removes
  the registration and then releases the graph normally. It is a synthetic
  dispatcher and staging fixture, not a physical interrupt from staged code.
- Standalone core Release: 174/174; runtime Debug: 43/43.
- ARM926 Versatile/PB QEMU: 70/70 native test images; the bridge and resolver
  cases run on the native test machine.
- DB2010: all enabled images build; 70 registered, three FAT32 images disabled.
  No patched model or real flash run is claimed.
- Doxygen, formatting and namespace checks pass. Meson mirrors CMake;
  local verification uses CMake. No LH or W810i changes.
