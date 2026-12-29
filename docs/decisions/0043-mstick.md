# 0043 — Memory Stick PRO through the native block contract

## Decision

The pinned DB2010 implementation already models Memory Stick PRO user
sector reads against a separate host backing file. We do not invent a
virtual controller or infer unseen physical register behavior. The
existing [DB2010 card model](https://github.com/danylokos/qemu-db2010/blob/60db24c5ce984972a8d57a17ba61edafd08e09a2/hw/arm/db2010-mstick.c)
defines the supported W810 register and packet behavior. The CNOR
implementation is independent of emulator internals and its public
protocol field meanings agree with the Linux
[Memory Stick protocol definitions](https://github.com/torvalds/linux/blob/master/include/linux/memstick.h)
and [PRO attribute capacity interpretation](https://github.com/torvalds/linux/blob/master/drivers/memstick/core/mspro_block.c).

```text
 native ELF loader / VFS
           |
         FAT32
           |
  primary partition byte extent (cnor_mbr)
           |
    cnor.block capability / cnor_block_t
           |
    Memory Stick PRO protocol (cnor_mstick_pro)
           |
    synchronous TPC transport contract
           |
    DB2010 GPIO detect/power + controller FIFO
           |
   separately attached card image in the model
```

The card protocol knows neither platform, MMIO addresses, VFS, MBR nor
the filesystem. It identifies PRO storage, reads the system-information
attribute and validates 512-byte logical data units, allocation geometry
and user capacity. Attribute lookup validates the count and unique
system-info entry, bounds the offset and size, and handles a system-info
prefix crossing an attribute sector boundary. No proprietary firmware
or filesystem image is required.

Read commands carry a checked big-endian LBA and count; the driver
handles buffer-request and command-end flags, exactly drains the
requested units, bounds polling, and rejects error/command-rejected
responses. Large block requests split at the 16-bit command-count
limit. There is deliberately no write callback or erase/format command.
A failed card transaction seals reads until power-cycle and
reinitialization; callers cannot silently resume a partial command.

The optional DB2010 host controller binds explicit MMIO resources
for the FIFO bank and GPIO. It checks active-low card insertion before
touching the FIFO, owns the power bit and detect direction, preserves
unrelated GPIO bits on release, waits for card-ready and completes
bounded PIO packets. Receive FIFO occupancy and packet completion
must be observed, rather than assumed. The host permits only the
read-only protocol operations used by this provider. Card IRQ is
disabled; this stage is synchronous polling, not an IRQ/DMA driver.
No physical phone compatibility or hotplug behavior is claimed.
A missing card fails before accessing the unmodeled controller.

The optional MBR reader independently validates all four primary
records (signature, boot flag, nonempty intervals, bounds and overlap).
It returns only the selected ordinary primary partition byte extent.
It does not interpret extended/GPT containers, filesystems, or CHS.
The board test binds the driver, publishes and borrows the generic
`cnor.block` native service, selects an MBR FAT32 partition, mounts it
through the existing FAT32 and VFS code, and closes/unmounts before
releasing the service and powering off. The portable core, FAT
mechanisms and filesystem ABI are unchanged.

## Independent image and model proof

The optional DB2010 composition requires a VFS build and selects the
card instead of either embedded FAT smoke image. Host tools generate
a 65 MiB card, primary FAT32 partition at LBA 128 with 131072 sectors,
and a long filename `/Long Program Folder/User Process Payload.elf`.
The actual independent ELF is copied into the volume via mtools.
The disk is supplied separately to the existing model's `pro-card`
profile; it is not embedded in the kernel or preloaded into guest RAM.
Every file byte read through the actual device path is compared with
the independently linked reference, with the regular protected ELF
process lifecycle executing afterward.

The stopped QMP snapshot independently verifies insertion, advertised
sector count, positive user sector reads and commands, zero writes and
powered-off state. A SHA-256 comparison of the backing image before
and after the native run additionally proves that no byte changed.
Only per-packet diagnostics are omitted in the card composition to avoid
a large combined panel/IRQ trace; device counters, status and exact
retained LCD pixels remain checked. The empty-slot and separately
corrupted MBR image checks must fail deterministically rather than boot
or access an absent register bank.

Use the prior native DB2010 toolchain/model setup and add:

```text
-DCNOR_QEMU_USE_VFS=ON -DCNOR_DB2010_USE_MSTICK=ON
```

Run `cnor_db2010_mstick_smoke` without display/keypad options,
or the prior full `cnor_db2010_user_service_smoke` with optional display,
keypad and user services. Run `cnor_db2010_mstick_negative` separately
for the two controlled failure cases. Only the opt-in card fixture
requires the host's dosfstools, mtools, sfdisk, truncate and dd.
No new host tool or driver is necessary for normal core builds.

## Verification

Eighteen focused ordinary hosted cases verify MBR extent/signature,
nonoverlap, invalid record/partition rejection, differing logical
sector sizes, strict bounds, independent TPC command framing,
attribute-prefix crossing, capacity, timeout, invalid identity,
multisector reads, card rejection and sealing on transfer failure.
313/313 hosted tests pass (311 ordinary and the two independent FAT
image tests); all eighteen new cases pass ASan and UBSan with leak
detection disabled in the restricted runner. Strict C99, Doxygen,
formatting and core-only builds pass.

Native DB2010 headless Release passes twice: 4,963 user sectors read,
4,970 card commands, zero writes. The full protected-user, LCD and keypad
composition passes Release (6,381 read sectors, 6,390 commands)
and Debug (7,056 read sectors, 7,065 commands). In all four runs,
the card was powered off after use and SHA-256 was unchanged.
The full compositions retain two observed keypad IRQs, eighteen
column reads and all 38,720 exact observed RGB565 panel pixels.
Both empty-slot and bad-MBR runs produce the expected controlled
failure and the bad-image checksum remains unchanged. The ordinary
headless no-card DB2010 boot also passes. The emulator at W810i
CNOR branch 1063859 required no change. No physical phone was flashed.
