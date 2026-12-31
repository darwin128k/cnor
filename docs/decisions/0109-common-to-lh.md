# 0109: Replace the common project with LH

`components/common` is removed. Its callers use LH directly. The submodule
directory `external/` is renamed to `libs/`, so LH is at `libs/lh`. It is now
pinned at `b146c6a5`.

## Mapping

Almost everything in the project already existed in LH:

| Removed | LH |
| --- | --- |
| `cnor_math_range_*` | `lh_interval_ropen_contains_range_by_size` (new) |
| `cnor_math_add_u64` | `lh_interval_closed_is_add_overflow` |
| `cnor_math_multiply_*` | `lh_interval_closed_is_mul_overflow`, `lh_numeric_mul_u64_full` |
| `cnor_str_equal` | `lh_str_ptr_equals` |
| `cnor_str_terminated` | `lh_str_ptr_find_of_null_terminator_by_size` |
| `cnor_bytes_is_zero` | `lh_str_ptr_find_not_of_chars` with a NUL set |

Only the range check was missing. It was added to LH, where the memory view, the
math slice and the TrueType reader now share it.

## Differences that need care

- `lh_interval_closed_is_add_overflow` assumes that the first operand is inside
  the interval. It does not replace a range check for an unchecked offset.
- `lh_interval_closed_is_mul_overflow` divides. ARM926 has no divide instruction
  and the kernels link no compiler runtime. The ELF32 reader uses it with a
  constant factor. The display takes a full 128-bit product instead.
- The GPT reader no longer checks two products that cannot overflow: the entry
  count and size are bounded, and the table begins inside a volume whose byte
  capacity was already validated.
- `cnor_str_equal` rejected null and empty names. The callers validate their
  names first. Three that accepted null now test it themselves: device
  compatibility, device resource lookup and extent file opening.

## Verification

- Windows: 453 CTest and 419 Meson tests pass. The nine tests of the removed
  project are gone; LH tests the mechanisms.
- Linux: all six projects build and pass their tests separately, and the whole
  tree passes in Debug, where the LH asserts are active.
- QEMU: every x86 and ARM Versatile profile and the NOR XIP profile pass.
- DB2010 is only compiled; it was not run on a device.
- Formatting, namespace and Doxygen checks pass. The changed CI workflow has not
  been run yet.
