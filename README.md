# Template-Rcpp

A developer template for an R package that exposes C++ classes through Rcpp
Modules. R installs the package with its standard compiler settings; an optional
CMake build tests the same C++ core independently of R.

This is a working example, **not a package ready for submission unchanged**.
Replace the placeholder maintainer and example functionality before submitting
your derived package. See [CRAN-SUBMISSION.md](CRAN-SUBMISSION.md).

## Start a package

1. Choose **Use this template** on GitHub, then clone your new repository.
2. Choose a valid, available R package name and replace `Template` in
   `DESCRIPTION`, `NAMESPACE`, the package help page (including its filename),
   `tests/datatype.R`, and the commands below. Update the CMake project name and
   header guard as appropriate. The GitHub repository name may contain a hyphen;
   the R package name may not.
3. Set your real author/maintainer name and email in `Authors@R`; update `Title`,
   `Description`, `Version`, `URL`, and `BugReports`. Preserve applicable original
   copyright and license notices when retaining this template's code.
4. Run `Rcpp::compileAttributes(".")` after renaming the package or changing module
   registrations, and commit `src/RcppExports.cpp` (and `R/RcppExports.R` if created).
   Do not edit generated registration code by hand.
5. Add your functionality, document its public interface, and extend both test
   suites. Follow [CONTRIBUTING.md](CONTRIBUTING.md).

## Build, install, and check the R package

Install R, its platform build tools (Rtools on Windows; Xcode Command Line Tools
on macOS), a C++17 compiler, and Rcpp:

```r
install.packages("Rcpp")
```

From the repository root:

```sh
R CMD build .
R CMD check --as-cran Template_1.0.tar.gz
R CMD INSTALL Template_1.0.tar.gz
```

A full manual check needs a working LaTeX installation. Install Pandoc for
Markdown checks and, on Unix-like systems, `checkbashisms` for shell portability
checks (for example, from Debian devscripts or Homebrew). For local iteration
without LaTeX, add `--no-manual` to `R CMD check`; perform the full check before
submission. Installation requires no CMake, Catch2, downloads, or special shell
configuration. `src/Makevars` uses R's compiler and linker settings on all platforms.

```r
library(Template)
x <- methods::new(DataType, 3L, 1.5)
x$Values()       # 1.5 1.5 1.5
x$Size()         # 3
x$PrintValues()  # one value per line
```

The container stores single-precision values. Invalid lengths and non-finite or
out-of-range initial values produce R errors; an empty container is supported.
See `?DataType` for the complete interface.

## Standalone C++ development

With CMake 3.20 or later and a C++17 compiler:

```sh
cmake -S . -B build -DTEMPLATE_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug --parallel 2
ctest --test-dir build -C Debug --output-on-failure
```

On POSIX systems the convenience scripts are also available:

```sh
./config.sh -t
./clean_build.sh -j 2
ctest --test-dir bin -C Debug --output-on-failure
```

The `template` CMake target is a static library containing the R-independent
core. Consumers can link it from another CMake project using `add_subdirectory`.
R-specific validation, conversion, console output, and interrupt checks live in
`src/DataTypeModule.cpp`. For standalone output pass a stream to
`DataType::PrintVal(stream)`; the R method remains `PrintValues()`.

## Layout and checks

- `R/`, `NAMESPACE`, `man/`: R module loading, explicit exports, and executable examples.
- `src/`, `inst/include/`: the native adapter and C++ core.
- `tests/datatype.R`: installed-package tests, run by `R CMD check` using base R.
- `tests/cpp-tests/`, `prerequisites/`: standalone Catch2 regression tests.
- `.github/workflows/`: R release checks on Linux, macOS, and Windows, plus Linux
  R-devel/oldrel and standalone C++ tests on all three platforms.
- `.Rbuildignore`: excludes development tooling from the source tarball without
  deleting it. `cleanup` removes only package compilation outputs.

CI treats R check warnings and notes as failures, with CRAN incoming checks
disabled for the unsubmitted template. Incoming checks and the PDF manual still
need to be checked for a real submission. No workflow publishes to CRAN.

## License and provenance

The package retains its original `GPL (>= 2)` declaration and KAUST copyright.
The repository's existing `LICENSE` contains the GPL v3 text; it is excluded from
the source tarball because R supplies the standard GPL license texts. This does
not change the declared license grant. The developer-only Catch2 dependency has
its own Boost license in `prerequisites/libraries/catch/LICENSE_1_0.txt`.

For a larger application of this approach, see [MPCR](https://github.com/stsds/MPCR).
