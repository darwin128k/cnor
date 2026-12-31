# 0095: Move ELF32 and diagnostic output out of LH

LH holds data and arithmetic mechanisms that are useful without an operating
system. Two components did not fit that boundary. The console writer is a
diagnostic output contract used only by CNOR boot targets and UART adapters.
The ELF32 reader accepts only the static executables that the process loader
supports, and that loader is its only production consumer.

Core now owns both:

- `cnor/elf32.h` with the `cnor_elf32` target and `CNOR_ELF32_*` layout
  constants. It remains a separate target, selected by the process loader,
  and declares its LH dependencies privately.
- `cnor/console/writer.h`, a header-only contract. The kernel still requires
  no output provider.

The hosted ELF fixture moves with its tests and becomes `cnor_elf32_fixture`.
The `lh_elf32*` and `lh_console_writer` targets, headers and symbols are
removed without compatibility aliases, since all consumers are in this
repository. Parsing rules, structure layouts and callback signatures are
unchanged. The LH isolation probe uses the pixel header as its unrelated
component instead of ELF32.

Verification on Windows x64: 496 aggregate CTest cases and 462 Meson cases
with GCC, every project built and tested alone, standalone LH with 49 cases
in both build systems, the LH isolation check, and a Clang build of the
portable projects without standard headers. The affected x86 and ARM926
sources pass a Clang syntax check for their targets. Native linking, QEMU
and Doxygen were not run locally.
