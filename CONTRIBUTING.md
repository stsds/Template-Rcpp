# Developing from the template

Keep the portable core free of R headers. Add core source files to
`src/Makevars`'s `OBJECTS` list and the corresponding CMake target. R and CMake
must compile the same core sources. Keep R-specific behavior in the module
adapter, use Rcpp exceptions/output, and check for user interrupts in long loops.

The module name `DataTypeTest` is independent of the R package name. If you change
it, update `R/template.R`, the registration assertion in `tests/datatype.R`, and
regenerate attributes with `Rcpp::compileAttributes(".")`. After adding an Rcpp
export or module, commit the generated exports. The DLL name in `NAMESPACE` and
`R_init_<package>` must match the `Package` field exactly, including case.

The Rd files in `man/` are maintained directly; roxygen2 is not required. Document
all exports and return values and include short, runnable examples. Use base R
regression tests in `tests/`; if you adopt testthat, declare it in `Suggests` and
add the standard test runner.

Before opening a pull request:

```sh
Rscript -e 'Rcpp::compileAttributes(".")'
R CMD build .
R CMD check --as-cran Template_1.0.tar.gz
cmake -S . -B build -DTEMPLATE_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug --parallel 2
ctest --test-dir build -C Debug --output-on-failure
```

Use the tarball name matching your package/version. A local `--no-manual` check
is useful without LaTeX but is not the complete submission check. Keep tests
small and deterministic, avoid network access, and write temporary test data
only under R's temporary directory. Do not hard-code compiler optimization flags,
system library paths, or machine-specific instruction sets in package makefiles.

`cleanup` must remain safe in a working checkout. Add source-package exclusions
to `.Rbuildignore`, never delete developer sources or Git metadata to prepare a
release. Catch2 is vendored at a fixed version for offline C++ tests; preserve its
license and record any update in `prerequisites/README.md`.
