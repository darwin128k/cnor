# 0008 — Documentation generation is an optional build target

Source documentation is part of every contract, but generating HTML is not
part of the kernel build. Doxygen configuration belongs to the documentation
component under `docs/`, next to its independent CMake target.

A default configuration neither searches for Doxygen nor generates HTML.
To explicitly enable and run the documentation target:

```sh
cmake -S . -B build-docs -DCNOR_BUILD_DOCS=ON -DBUILD_TESTING=OFF
cmake --build build-docs --target cnor_docs
```

The generated configuration and HTML stay within the build tree
(`build-docs/docs/`). Enabling the target alone does not generate HTML;
it is excluded from the default build. The separate documentation CI job
invokes the same target with warnings treated as errors.
