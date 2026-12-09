// Copyright (c) 2023, King Abdullah University of Science and Technology
// All rights reserved. Distributed under GPL (>= 2).

#include <data-units/DataType.hpp>

DataType::DataType(std::size_t size, float value) : data_(size, value) {}

void DataType::DataTypeInit(std::size_t size, float value) {
    // Allocate before replacing the current data, preserving it on failure.
    std::vector<float> replacement(size, value);
    data_.swap(replacement);
}

void DataType::PrintVal(std::ostream& stream) const {
    for (float value : data_) {
        stream << value << '\n';
    }
}

float* DataType::GetData() { return data_.data(); }
const float* DataType::GetData() const { return data_.data(); }
std::size_t DataType::GetSize() const { return data_.size(); }
