# 0141: Exercise actual timer interrupts in native modules

The resource lifetime proof from 0140 calls real staged module callbacks
through logical fixtures. Keep that proof, including the independent
deadline and task checks. Add an exclusive hardware route only to the
optional x86 Multiboot and ARM Versatile/PB dynamic module smoke.

After the original boot clock session is stopped, each board reuses its
initialized native timer and controller. The ARM module identity space
also maps the timer and controller register pages. The new platform-only
route supplies a dispatcher, timer, source, frequency and masked idle
operation. The resident completion callback acknowledges the hardware
and notifies the timer contract; the actual IRQ slot and timer listener
both invoke code from the staged native image through the existing
managed bindings. No new portable API, module format, runtime manager or
dependency from core is introduced.

Each load cycle requires both code addresses to lie within the currently
protected image, then acquires two exact root references. Ordinary unload
must report busy before and after at least three real timer notifications.
The IRQ count, timer count and controller source must agree. IRQ delivery
is masked outside each idle operation. Stop the timer (mask the PIT line
or disable and clear the SP804), then confirm unload is still busy under
the remaining IRQ reference. Remove the exact IRQ binding and require zero
root references. With the image and arena released and the module callback
addresses cleared, bind resident handlers to the same hardware, require
at least three further actual interrupts and verify the retired module's
counters have not changed. Stop the timer, remove the resident slot and
finally detach the controller before leaving its identity space. Both
existing load cycles must succeed. The new required marker is
`module hardware IRQ and timer OK`.

This is a serialized single-CPU supervisor test in QEMU, not an SMP
synchronization protocol. A latched PIT edge may later be delivered to the
new resident handler, never to the removed module binding. The idle-return
limit and the smoke's external timeout reject stalled delivery. The
deadline and task callbacks remain logical fixtures; this change does not
claim a module executes on a suspended native task stack. DB2010 retains
the previous logical-only module resource proof, with no board hardware
route and no physical flash operations.

## Verification

- ARM Versatile/PB and x86 unsigned and signed FAT32/VFS smoke boots
  pass with the new mandatory marker. Three additional unsigned boots on
  each architecture pass (ten dynamic smoke boots, two full cycles each).
- Default QEMU smoke without dynamic modules passes on both architectures.
- Linux Release 602/602, native ARM and x86 74/74 each.
- DB2010 Memory Stick/dynamic profile compiles; not run on a DB2010
  emulator or physical device.
- Doxygen, clang-format and namespace checks pass. No changes to LH,
  the filesystem providers, W810i repository or public kernel contracts.
