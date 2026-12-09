// Copyright (c) 2023, King Abdullah University of Science and Technology
// All rights reserved. Distributed under GPL (>= 2).

#include <Rcpp.h>
#include <data-units/DataType.hpp>
#include <cmath>
#include <limits>

namespace {
std::size_t checked_size(double size) {
    if (!std::isfinite(size) || size < 0 || std::floor(size) != size ||
        size > std::numeric_limits<int>::max()) {
        Rcpp::stop("size must be a finite, non-negative whole number <= .Machine$integer.max");
    }
    return static_cast<std::size_t>(size);
}

float checked_value(double value) {
    if (!std::isfinite(value) ||
        std::fabs(value) > std::numeric_limits<float>::max()) {
        Rcpp::stop("value must be finite and representable as a single-precision number");
    }
    return static_cast<float>(value);
}

// Keep R-specific validation, allocation, output and interrupts at the boundary.
class RDataType {
public:
    RDataType(double size, double value)
        : data_(checked_size(size), checked_value(value)) {}

    Rcpp::NumericVector Values() const {
        Rcpp::NumericVector result(data_.GetSize());
        for (std::size_t i = 0; i < data_.GetSize(); ++i) {
            if (i % 1024 == 0) Rcpp::checkUserInterrupt();
            result[i] = data_.GetData()[i];
        }
        return result;
    }

    int Size() const { return static_cast<int>(data_.GetSize()); }

    void PrintValues() const {
        for (std::size_t i = 0; i < data_.GetSize(); ++i) {
            if (i % 1024 == 0) Rcpp::checkUserInterrupt();
            Rcpp::Rcout << data_.GetData()[i] << '\n';
        }
    }

private:
    DataType data_;
};
} // namespace

RCPP_MODULE(DataTypeTest) {
    Rcpp::class_<RDataType>("DataType")
        .constructor<double, double>("Create a container with size copies of value")
        .method("Values", &RDataType::Values, "Return a copy of the stored values")
        .method("Size", &RDataType::Size, "Return the number of values")
        .method("PrintValues", &RDataType::PrintValues, "Print values to the R console");
}
