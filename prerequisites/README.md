# Developer-only dependencies

`libraries/catch/catch.hpp` is the unmodified Catch2 v2.13.10 single header:
https://github.com/catchorg/Catch2/releases/tag/v2.13.10

Source: https://raw.githubusercontent.com/catchorg/Catch2/v2.13.10/single_include/catch2/catch.hpp

Copyright (c) 2022 Two Blue Cubes Ltd. Distributed under the Boost Software
License 1.0; the complete license accompanies the header as `LICENSE_1_0.txt`.
This fixed version keeps the existing Catch2 v2 test API and is vendored so
standalone tests do not download dependencies at configure/build time.

CMake and Catch2 are used only for development. This directory and the standalone
C++ test harness are excluded from the R source package by `.Rbuildignore`.
The installed-package tests in `tests/datatype.R` run during `R CMD check`.
