# CNOR

CNOR is an experimental, contract-driven, modular operating-system kernel written in ISO C99.

## Goal

The kernel is the source of truth for reusable mechanisms. Platform-specific implementations connect through explicit contracts; the portable subset can eventually be extracted reproducibly into Legacy Helper (LH), which targets hosted systems. CNOR and LH remain independent projects. The existing LH architecture is a reference for comparison, not an implementation to copy blindly.

## Architecture

```text
Firmware / bootloader
          |
    External boot adapter
          |
    Boot contract
          |
    CNOR entry
          |
    Module lifecycle & independent mechanisms
          |
    Internal hardware adapters
          |
    Processor / board / devices
```

- A boot adapter translates its environment into one CNOR entry contract.
- Shared mechanisms must not depend on platform-specific headers.
- A module has an explicit lifecycle and dependencies; built-in and future loadable implementations must use the same contract.
- Filesystems, graphics, networking and other optional services may be absent.
- The initial target is a small, testable kernel, not a feature-complete OS.

## Development history

Each step should have a small reviewable commit, tests where possible, and a decision record explaining the interface and its limits. The first step is the boot and module contracts. Hardware boot, dynamic loading and graphics are subsequent experiments; they are not implemented yet.

## Current milestone

The first C11 contract implementation and its hosted tests are documented in [Decision 0001](docs/0001-entry-and-modules.md).

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

This tests the portable core, not a bootable operating system.

Contributor conventions: [AGENTS.md](AGENTS.md) and [Decision 0002](docs/0002-project-layout.md).

API documentation: run `doxygen Doxyfile`. See [Decision 0003](docs/0003-documentation.md).

Portability baseline: [Decision 0004](docs/0004-c99.md).

Formatting: [Decision 0005](docs/0005-formatting.md), clang-format 19.1.7.
