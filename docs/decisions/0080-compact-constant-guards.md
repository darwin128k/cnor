# 0080 — Compact short constant guards and independent LH rules

An individually guarded, single-line object-like macro definition is a
three-line block without an empty line before its closing directive:

```c
#ifndef LH_EXAMPLE_LIMIT
#    define LH_EXAMPLE_LIMIT 16u
#endif /* LH_EXAMPLE_LIMIT */
```

Header guards, substantive conditions, function-like macros and multiline
definitions retain the empty line. All closing condition comments remain
mandatory and identify the opening condition. The format checker now
distinguishes the compact case from larger blocks, including nested
conditions, instead of requiring a blank line for every closing directive.

The root AGENTS.md reflects this exception. LH also receives its own
standalone AGENTS.md covering its dependency boundary, C99, CMake 3.10,
Meson, naming, Doxygen, compile-time checks and formatting. Its rules will
travel with the library if it is extracted later.

Removed 999 empty lines across 118 source/header/assembly files; no
nonempty source lines or preprocessor meanings changed. Negative style
checks rejected a blank in a compact block, a missing blank after a nested
compact block and a mismatched closing condition label. All 490 CTest and
456 Meson cases passed, as did 59/59 standalone LH tests in both builds,
Doxygen, formatting, 53 namespace markers and the native NOR XIP smoke.
