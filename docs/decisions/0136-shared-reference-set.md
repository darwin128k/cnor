# 0136: Share counted reference ownership with LH

CNOR's service registry used an intrusive list of exact caller-owned leases
to prevent withdrawing live providers. A scalar counter alone could not
detect a copied lease being released. The underlying ownership mechanism
does not depend on CNOR, services or executable formats.

The registry now borrows LH's independent `lh_ref_set_t` and embeds one
`lh_ref_set_ref_t` in each capability lease. The immutable provider descriptor
is the object identity; multiple capabilities or versions of the same
provider count towards the same object. LH implements token membership,
acquisition, release and counting using its existing intrusive list.
The count is derived from live tokens; there is no second mutable counter.
No heap or destructor is required. A copied set or lease is rejected.
A registry and its lease storage must remain at stable addresses.

The registry still owns publication, dependency ordering, capability and
version matching; these are not part of the generic reference model.
`cnor_service_ref_count(registry, id)` counts only exact live references (zero
ID counts all), and withdrawal separately checks declared dependencies.
The module loader, service imports, resolver and managed IRQ binding reuse
that ownership through the existing runtime. The native OS loader still
uses native handle ownership, not a second invented native reference count.

Callers serialize acquisition, access and teardown. No atomic or SMP
guarantee, automatic tracking of raw pointers, or automatic unload is
introduced. Count and verification walk live references; reference
storage is caller-owned. No CNM, boot, or service protocol changes.
The registry and lease C layouts change; consumers must rebuild.

## Verification

- LH portable reference model: three cases, including exact counts for
  multiple objects, copied token/set rejection, independent owners,
  repeat release and invalid/checked forms; eight loader cases still pass.
- LH Release and no-OS Debug tests pass; 587 independent headers compile;
  Cortex-M0 builds. Checked failure wrappers link separately to avoid
  pulling diagnostic termination into a native kernel that uses try forms.
- CNOR Linux Release: 579/579; standalone runtime Debug: 47/47.
- QEMU ARM Versatile/PB: 71/71; DB2010 enabled images build (71 registered,
  three FAT32 images disabled), no custom DB2010 model run or physical flash.
- CNOR Doxygen, formatting and namespace checks pass.
- LH pin: `fb03e28e633e8642a2022c462e388356d03bcf11` (11/11 CI jobs).
- At this pin, both ARM DTB and x86 QEMU FAT32/VFS dynamic and signed
  module smoke boots pass, including authentication, dependency resolution,
  simultaneous signed modules, code write protection and load/unload.
