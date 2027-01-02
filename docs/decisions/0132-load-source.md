# 0132: Share the complete image source boundary

The module resolver and the device catalog previously shared a module-specific
callback type and each checked its result separately. The optional CNM and ELF
file bridges also each implemented a complete VFS read.

Core now owns the independent `cnor_load_source` target and
`cnor/load/source.h`. A source supplies a complete bounded image from a
caller-selected locator to caller-owned storage. The shared read helper accepts
only a successful callback with a nonzero count within the destination buffer.
On failure no count is published and the bytes must be disregarded. The adapter,
not the loader, owns source cleanup. It does not depend on VFS or executable formats.

The existing module and device catalog typedefs remain aliases of the same
descriptor and callback; their layouts and calling convention do not change.
The canonical structure tag is now `struct cnor_load_source`; code using the
former raw tag must use the existing typedef or the canonical tag.

The independent FS project owns `cnor_fs_vfs_read`, which reads a whole
nonempty file with a stable size and supports short transfers. The helper does
not close the borrowed file, publish a size on failure or depend on core.
The CNM compatibility bridge maps neutral read results to the existing module
status. ELF uses the same helper without depending on the module bridge.

This is the acquisition stage, not a universal executable loader. CNM still
authenticates its signed envelope and owns native staging and lifecycle. ELF
still owns process page preparation and address-space isolation. Neither loads
unverified bytes as a result of this change. A future RAM/ROM source or native
OS library backend may compose the appropriate contracts without inheriting
CNM's format, filesystem requirements or process policy. LH is unchanged.

## Verification

- Linux Release: 562 hosted cases pass, including source arguments, successful
  reads, invalid reported counts, short file transfers, premature end, empty and
  oversized files, and the final VFS cursor.
- Independently configured core and fs: 169 and 163 cases pass respectively.
- ARM926 Versatile/PB QEMU: all 68 native images pass.
- DB2010: all enabled test images build. 68 tests are registered with three
  FAT32 images disabled for memory requirements; no patched-model run is claimed.
- Doxygen and the formatting check pass. Meson mirrors CMake's target
  dependencies; the above local runs use the reference CMake build.
