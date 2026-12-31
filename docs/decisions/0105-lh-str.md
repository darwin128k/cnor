# 0105: Name LH string components str

`text` holds exact comparison and bounded termination of byte strings, plus
UTF codecs. It has no fonts, layout or output, while drawing engines use the
word text for exactly that. The components take the shorter name that the
original LH uses for strings, including its UTF-8 codec:

| Before | After |
| --- | --- |
| `lh/text.h`, `lh_text` | `lh/str.h`, `lh_str` |
| `lh/text/utf8.h`, `lh_text_utf8` | `lh/str/utf8.h`, `lh_str_utf8` |
| `lh/text/utf16.h`, `lh_text_utf16` | `lh/str/utf16.h`, `lh_str_utf16` |
| `lh/text/unicode/scalar.h`, `lh_text_unicode` | `lh/str/unicode/scalar.h`, `lh_str_unicode` |

Functions and macros follow, for example `lh_str_equal` and
`LH_STR_UTF8_MAX_BYTES`. The four components stay independent, and `str` is a
semantic folder beside `math`, `memory`, `hash` and `draw`, not part of the
transparent core. The scalar limits keep their established `LH_UNICODE_*` names.

Behavior does not change. All CNOR consumers are migrated; there are no aliases
for the previous names.

Verification: 496 CTest and 462 Meson cases on Windows x64, and a Clang build
without standard headers. In WSL, all four components build alone; the
isolation check, all x86 and ARM Versatile QEMU profiles and the NOR XIP check
pass; DB2010 builds; Doxygen reports no warnings.
