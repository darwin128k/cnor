# 0133: Read named images directly from memory

A board or boot composition may already hold complete images in RAM or
memory-mapped read-only storage. Requiring a disk, filesystem or module-specific
reader would make that use unnecessarily dependent on another component.

The optional `cnor_load_source_memory` target implements the generic
`cnor_load_source_t` contract. The caller supplies stable storage for the
catalog and an immutable array of named byte spans. Initialization checks
that each name is nonempty and unique (case-sensitive), each image is
nonempty and numerically bounded, and the catalog is disjoint from the table and image spans
it borrows. The empty catalog is valid. Invalid initialization does not
replace an existing descriptor.

The source looks up the chosen locator and copies the whole image into the
caller-provided scratch. The destination must be disjoint from the borrowed
objects; overlap with the catalog, entry array or any image is rejected.
Missing images, insufficient storage and invalid arguments do not publish
a count. No allocation, filesystem, hardware driver or special image format
is required. Numerical range checks cannot establish access permission;
the caller supplies real, readable objects and keeps their names and bytes
unchanged.

This is acquisition from directly readable memory, not execution in place.
It does not read volatile MMIO, write or erase flash, perform native staging,
or bypass signature verification. The existing CNM resolver still authenticates,
validates and activates the graph, and drains owned dependencies on failure.
ELF and other format consumers can use the same source API when composing a
loader. LH and the production runtime remain unchanged.

## Verification

- Linux Release: all 570 hosted cases pass. Five new source cases cover
  RAM and static read-only bytes, exact names and counts, capacity, missing
  images, invalid entries, oversized counts, overlap and empty catalogs.
- Three new resolver cases use the memory adapter directly for a signed
  graph, a rejected signature and a missing root, checking reverse cleanup.
  The existing graph fixture verifier tests policy control flow, not
  cryptographic strength. Existing cryptographic contracts are unchanged.
- Standalone core Debug: 174/174; standalone runtime Release: 38/38.
- ARM926 Versatile/PB QEMU: 69/69 native images. Both affected native test
  images were also rebuilt and rerun after making the ROM fixture static.
- DB2010: all enabled images build; 69 tests registered, three FAT32 images
  disabled for capacity. The patched DB2010 model was not run and no physical
  flash was accessed.
- Doxygen, formatting and namespace checks pass. Meson mirrors the targets;
  verification above uses CMake.
