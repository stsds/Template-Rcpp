# Adapting this template for a CRAN submission

The template demonstrates package infrastructure. A passing automated check does
not establish that the example has the substantive contribution CRAN requires.
Submit a completed package with its own documented purpose, not this skeleton.

## Package-specific preparation

- Choose a valid name that does not conflict with current or archived CRAN or
  Bioconductor packages. Update every package-name reference and regenerate Rcpp
  attributes, as described in the README.
- Replace `Your Name <your.name@example.org>` with the consenting maintainer's
  actual name and working email; credit the real authors and copyright holders.
- Replace the example title/description with the actual functionality, using
  references when appropriate. Update the version and repository/issue URLs.
- Confirm licensing and third-party attribution; retain notices for reused code.
- Document every exported object, all arguments and return values. Keep examples
  executable, quick, and free of network and persistent filesystem side effects.
- Test invalid inputs, empty inputs, native memory ownership, and numerical
  behavior. Ensure any parallel examples/tests use at most two cores.

## Check the exact release tarball

```sh
R CMD build .
R CMD check --as-cran Template_1.0.tar.gz
```

Use your actual package name/version. Run with current R release and R-devel and
review results across Linux, Windows, and macOS. Include a full manual build with
LaTeX. CI skips the PDF manual and CRAN incoming checks; it is not the final
submission result. Do not suppress incoming checks in the final local check.

Inspect the tarball for binaries, accidental data, build output, and developer
files. Resolve errors, warnings, and significant notes. Explain unavoidable
notes (including a first submission) using the actual results in a local
`cran-comments.md`; do not copy claims of clean checks from someone else's run.
For published derivatives, assess reverse dependencies before release.

Consult the current official sources before submission:

- [CRAN Repository Policy](https://cran.r-project.org/web/packages/policies.html)
- [Writing R Extensions](https://cran.r-project.org/doc/manuals/r-release/R-exts.html)
- [CRAN submission portal](https://cran.r-project.org/submit.html)

Submission is a maintainer decision; this repository does not automatically
submit or publish a package.
