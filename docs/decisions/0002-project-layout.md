# 0002 — A project made of independent parts

Status: agreed project convention.

The owner chose fine-grained folders as isolation boundaries, analogous to
namespaces. A source tree is itself a composition of replaceable pieces.

```text
CMakeLists.txt        assembly of parts
AGENTS.md             rules for contributors and agents
docs/                 design history
include/cnor/
  boot/               handoff data: memory, framebuffer, info
  module/             descriptor, session, status, callbacks
src/cnor/
  boot/               validation mechanism and its target
  module/             module lifecycle and its target
  kernel/             entry mechanism and its target
adapters/boot/        external adapter implementations (future)
tests/src/cnor/       tests
```

A public type uses snake_case and an immediate `_t` typedef after its named
definition. A callback is an independently includable entity. No broad
types umbrella. The build targets `cnor_boot`, `cnor_module` and
`cnor_kernel` express their dependencies rather than collecting unrelated
features in one library. The `cnor_core` convenience target assembles the
current kernel; consumers can choose smaller parts.

This intentionally reorganizes the first milestone without adding a
platform or changing its behavior. The API is experimental and may change.

Verification: GCC 14.2, CMake Release. All nine tests passed again after the
reorganization. Each part is a separate static library.
