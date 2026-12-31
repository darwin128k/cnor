# 0074 — Keep the Meson composition entry point at the root

The internal project directory was subsequently renamed to `components/`;
see [Decision 0075](0075-components-layout.md). The paths below record this decision at the time.

The root CMake file is the reference composition entry point. Its optional
Meson counterpart now follows the same layout: `meson.build` and
`meson_options.txt` live next to `CMakeLists.txt`, not among the internal
projects.

Meson normally reserves `subprojects/` for wrapped external dependencies.
Set the root project's `subproject_dir` to `external` so this reservation
does not conflict with CNOR's established project directories. Enter the
selected internal projects using `subdir('subprojects' / cnor_project)`.
No third-party wrap or new runtime dependency is introduced. The six
portable project files, selection rules and public contracts are unchanged;
the native platform and documentation targets remain CMake-only.

From the repository root:

```sh
meson setup build-meson
meson compile -C build-meson
meson test -C build-meson
```

Use a new build directory if the former source root was `subprojects/`.

Verified with Meson 1.7.0 and GCC 14.2: 131 targets configured, 456/456
portable tests passed, and the partial foundation/fs selection passed
173/173. Selecting only core still rejects its missing foundation
dependency. The reference CMake build passed all 490 tests. No C contract,
CMake target, module implementation or namespace marker changed.
