# 0003 — Documentation is part of every contract

CNOR uses a single authoritative contributor rule file at the repository root.
It mandates multiline Doxygen blocks, explicit briefs, parameters, return
values and contract details. Markdown decision records explain rationale and
verification; they do not duplicate the contributor rules. The CI documentation
job treats Doxygen warnings as errors.

A strict C99 experiment compiled the current portable sources with GCC 14.2
and passed all nine hosted tests. This demonstrates that these sources do not
yet require C11-only features. The configured baseline remains C11 pending a
decision about older targets.
