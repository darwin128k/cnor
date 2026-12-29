# 0005 — Consistent C formatting and readable comments

Use clang-format 19.1.7 with the owner's chosen formatting preferences:
Allman braces, a separate return-type line, 100-column code width and
four-space indentation. Function bodies and enums are not compressed.

Doxygen comments use meaningful phrase boundaries. The code formatter cannot
automatically reflow them. This is a presentation convention only, not a
dependency on another implementation.

Verification: clang-format 19.1.7 dry run with warnings as errors passed.
After formatting, the strict C99 Release build and all nine hosted tests
also passed. CI includes the same pinned formatter check.
