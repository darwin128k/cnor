# 0090: Independent LH compiler component

Compiler facts and project attribute policy are different contracts. Put
compiler detection, the existing target ABI adapters and native attribute
spellings in the independent header-only `lh_compiler` component.
`lh_base` publicly depends on that component because its primitive headers
consume the compiler ABI. The compiler component has no dependency on base,
any other LH component, CNOR or the standard library.

The existing ABI adapter header paths and primitive C types remain unchanged.
Compiler-owned compile-time identifiers now use the `LH_COMPILER_*`
namespace, including the custom ABI selector `LH_COMPILER_ABI_HEADER` and
the `LH_COMPILER_ABI_*` type and limit macros. Existing custom ABI adapters
must migrate these macro names; the actual native calling ABI is unchanged.

Native declarations are exposed individually under `lh/compiler/attribute/`.
Unsupported extensions are not presented as supported. The thread-local
header describes syntax only; it does not supply thread-local runtime
storage. No project-level `lh/attribute/` defaults or kernel changes are
introduced. The existing pointer-width option still validates the actual
compiler ABI instead of guessing it from the CPU or operating system.

Verification: standalone compiler and base builds, aggregate LH and CNOR
tests, Meson parity, a negative dependency visibility check, strict C99
without compiler standard include paths, 32-bit pointer ABI verification
and rejection of an incompatible requested width. Documentation and
formatting remain mandatory.
