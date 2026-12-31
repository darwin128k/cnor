# 0086 — Use established, consistent abbreviations

Use the conventional systems abbreviation `addr` instead of `address`
for the LH address contract. Move its three public headers and matching
limits probe into `lh/addr/`; update all LH and CNOR include paths, guard
names, internal ABI check identifiers, and the address test selector
accordingly. No forwarding headers or overlapping old namespace are
added.

The public native pointer types (`lh_uintptr_t`, `lh_intptr_t`), limit
macros and `LH_POINTER_BITS` option retain their representation and
names. Only the logical header path and internal spellings change.
Both agent rule files now prefer established, unambiguous abbreviations
used consistently; unfamiliar abbreviations are avoided.

Verification: compared all 735 original C/header/assembly files with the
new versions, applying only the documented renamings and ignoring
formatting whitespace; all 75 affected files matched with no other
token changes. All 490 CTest and 456 Meson cases passed, as did 59/59
standalone LH in both builds, explicit pointer-width validation,
freestanding compilation without standard includes, isolation probe,
Doxygen, formatting and 114 namespace markers. Real x86 and ARM926
boots and the positive/negative NOR XIP test passed; both images stayed
unchanged.
