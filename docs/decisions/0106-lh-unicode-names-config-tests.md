# 0106: Align LH Unicode constants and test the C standard contract

The constants of the string codecs kept a shorter prefix than their paths.
They now follow the component that defines them:

- `LH_UNICODE_*` in `lh/str/unicode/scalar.h` becomes `LH_STR_UNICODE_*`,
  for example `LH_STR_UNICODE_MAX`.
- The private UTF-8 and UTF-16 format constants become `LH_STR_UTF8_*` and
  `LH_STR_UTF16_*`.

Values do not change. Only the LH codecs used these names, and there are no
aliases. This removes the exception recorded in 0105.

`lh_config` had only a compile probe. It now has two cases: the detected C
standard must agree with the compiler, and a value supplied by the build must
take precedence. A configuration probe requires a version before C99 to be
rejected, after first compiling the unmodified header.

Verification: 498 CTest and 464 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, every component above builds alone; the
isolation check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check
pass; DB2010 builds; Doxygen reports no warnings.
