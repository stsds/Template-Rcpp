// Copyright (c) 2023, King Abdullah University of Science and Technology
// All rights reserved. Distributed under GPL (>= 2).

#include <libraries/catch/catch.hpp>
#include <data-units/DataType.hpp>
#include <sstream>
#include <utility>

TEST_CASE("Fractional values survive construction", "[DataType]") {
    const DataType values(50, 1.5f);
    REQUIRE(values.GetSize() == 50);
    for (std::size_t i = 0; i < values.GetSize(); ++i) {
        REQUIRE(values.GetData()[i] == 1.5f);
    }
}

TEST_CASE("Empty containers and reinitialization are safe", "[DataType]") {
    DataType values(0, 1.5f);
    REQUIRE(values.GetSize() == 0);
    values.DataTypeInit(3, -2.25f);
    REQUIRE(values.GetSize() == 3);
    REQUIRE(values.GetData()[2] == -2.25f);
    values.DataTypeInit(0, 0.0f);
    REQUIRE(values.GetSize() == 0);
}

TEST_CASE("Copies own their data independently", "[DataType]") {
    DataType original(2, 1.5f);
    DataType copy(original);
    copy.GetData()[0] = 9.0f;
    REQUIRE(original.GetData()[0] == 1.5f);
    DataType assigned(0, 0.0f);
    assigned = original;
    original.DataTypeInit(1, -1.0f);
    REQUIRE(assigned.GetSize() == 2);
    REQUIRE(assigned.GetData()[0] == 1.5f);
    DataType moved(std::move(assigned));
    REQUIRE(moved.GetSize() == 2);
    REQUIRE(moved.GetData()[1] == 1.5f);
}

TEST_CASE("Core output uses a caller-provided stream", "[DataType]") {
    std::ostringstream output;
    DataType(2, 1.5f).PrintVal(output);
    REQUIRE(output.str() == "1.5\n1.5\n");
    std::ostringstream empty_output;
    DataType(0, 0.0f).PrintVal(empty_output);
    REQUIRE(empty_output.str().empty());
}
