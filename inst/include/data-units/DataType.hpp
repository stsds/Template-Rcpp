// Copyright (c) 2023, King Abdullah University of Science and Technology
// All rights reserved. Distributed under GPL (>= 2).

#ifndef TEMPLATE_DATATYPE_HPP
#define TEMPLATE_DATATYPE_HPP

#include <cstddef>
#include <ostream>
#include <vector>

// The core has no R dependency; std::vector provides safe copy/move ownership.
class DataType {
public:
    DataType(std::size_t size, float value);
    void DataTypeInit(std::size_t size, float value);
    void PrintVal(std::ostream& stream) const;
    float* GetData();
    const float* GetData() const;
    std::size_t GetSize() const;

private:
    std::vector<float> data_;
};

#endif // TEMPLATE_DATATYPE_HPP
