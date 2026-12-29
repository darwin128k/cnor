# External boot adapters

Boot adapters translate the platform-specific start protocol into
`cnor_boot_info` and call `cnor_kernel_enter`.
GRUB/Multiboot, U-Boot, UEFI, device reset vectors and simulator handoffs
are possible providers. None is mandatory in the portable core.

No hardware boot adapter is implemented in this initial revision.
