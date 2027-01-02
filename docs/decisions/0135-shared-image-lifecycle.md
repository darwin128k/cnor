# 0135: Compose native module images through LH's loader model

LH 0.5.0 introduced `lh/core/loader.h` at f53e0b9: a synchronous
format-independent loading model that owns transition order and rollback
while the concrete backend reports actual ownership. CNOR now uses that
model at the native image boundary. CNOR links only LH core, not LH OS.

CNM parsing, binding-plan validation and signature authentication remain
where they were. The image adapter reports its existing staged ownership
and active runtime entry, and provides prepare (native stage and descriptor
construction), activate (ordinary runtime start), deactivate (ordinary
runtime stop) and release (native backend release). The neutral model
orders these operations and performs rollback. The adapter retains the
original CNOR status through successful cleanup, and a failed release still
takes precedence and leaves the image owned for retry.

The stable image now also has an operation guard. It rejects reentry into
the same image during stage, start, stop and release even though the LH
workflow record itself is temporary. Caller-side serialization still
applies; the flag does not synchronize CPUs or interrupts. Public function
signatures and the serialized CNM format are unchanged. The caller-owned
image structure grows by one flag; rebuild consumers with the new headers.

The existing signed resolver still controls trust and dependency order,
and its runtime leases still prevent a referenced module from being stopped.
The common loader does not make an absent stop callback asynchronous,
grant execute access or circumvent W^X. Prepared-but-invalid callbacks are
reported as cleanup ownership; native storage is never freed before a
successful stop of an active entry.

## Verification

- Linux Release: 579/579 hosted cases. Four new direct runtime image cases
  check reentry across all four lifecycle callbacks, invalid callback and
  failed start with retryable release, and active lifetime leases.
- Standalone runtime Debug: 47/47, without VFS.
- ARM926 Versatile/PB QEMU: 71/71 native images. DB2010 enabled images build,
  71 registered with three FAT32 images disabled; the patched model was
  not run. No physical flash accessed.
- Doxygen, formatting and namespace checks pass. Meson mirrors CMake.
- LH 0.5.0 is pinned at `7150eb052c27f660d272329870a177841df9bb1d`.
  All 11 CI jobs pass, including the Windows DLL export follow-up;
  production LH sources are unchanged from the tested loader revision.
