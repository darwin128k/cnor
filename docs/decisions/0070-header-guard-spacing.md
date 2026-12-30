# 0070 — Preprocessor block boundaries

Every project-owned C header separates its opening include guard from its
content with exactly one empty line. The matching `#ifndef` and `#define`
remain adjacent. Every closing preprocessor `#endif`, including nested
conditions and individually guarded constants, has a preceding empty line
and a C block comment identifying its matching opening condition.

The root `AGENTS.md` records this convention. The formatting check enforces
the spacing and requires labels before invoking clang-format. It verifies
that simple conditional expressions match their closing labels using a stack;
long multiline conditions have concise labels reviewed by hand.

All 442 tracked headers were inspected; 383 needed the opening empty line.
All 1,594 closing preprocessor directives in 524 source and header files
were labelled. Existing formatting violations in the recent foundation
and filesystem changes were also corrected. The GPT declaration retains
the single authoritative Doxygen description; the duplicate implementation
description was removed.

No contract, implementation logic or build dependency changed.
The Release host build passed all 479 CTest cases. The full formatting check
and Doxygen generation passed. Negative checks rejected a missing opening
empty line, missing closing empty line, absent label and mismatched nested label.
