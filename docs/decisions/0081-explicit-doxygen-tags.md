# 0081 — Explicit Doxygen typedef and macro tags

The root and standalone LH agent rules require `@typedef` with the exact
declaration and `@def` with the macro name or signature, along with
`@brief`. Doxygen's command is `@def`, not `@define`. Header guards
are not API constants. Existing source comments will be migrated in a
separate documentation change, with warnings treated as errors.

A minimal header using both commands generated correctly identified
typedef and macro entries in Doxygen 1.9.8 XML without warnings.
