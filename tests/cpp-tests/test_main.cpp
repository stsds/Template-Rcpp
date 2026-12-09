// Copyright (c) 2023, King Abdullah University of Science and Technology
// All rights reserved. Distributed under GPL (>= 2).

#define CATCH_CONFIG_RUNNER
#include <libraries/catch/catch.hpp>

int main(int argc, char* argv[]) {
    // Propagate failures to CTest and CI.
    return Catch::Session().run(argc, argv);
}
