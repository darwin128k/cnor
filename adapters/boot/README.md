# External boot adapters

Boot adapters translate the platform-specific start protocol into
`cnor_boot_info` and call into the target's composition of
`cnor_kernel_enter`.
GRUB/Multiboot, U-Boot, UEFI, device reset vectors and simulator handoffs
are possible providers. None is mandatory in the portable core.

The first adapter is Multiboot v1: `multiboot/` parses and normalizes the
loader memory map. Its i386 entry is selected by the QEMU smoke target.
See [Decision 0006](../../docs/0006-multiboot.md).
