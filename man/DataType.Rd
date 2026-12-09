\name{DataType}
\alias{DataType}
\alias{Rcpp_DataType-class}
\title{A Numeric Container Implemented in C++}
\description{
The \code{DataType} module class stores a fixed number of single-precision
values. Construct an object with \code{methods::new(DataType, size, value)}.
}
\usage{
DataType
}
\format{An Rcpp module class generator.}
\details{
The constructor takes two positional arguments: \code{size}, a finite,
non-negative whole number no greater than \code{.Machine$integer.max}, and
\code{value}, a finite number whose magnitude does not exceed the largest
single-precision floating-point value. Available memory also limits the size.
Values are rounded to single precision; very small magnitudes may round to zero.
Missing and infinite values are rejected.

Objects provide the following methods:
\describe{
  \item{\code{Values()}}{Return a numeric vector containing a copy of the values.}
  \item{\code{Size()}}{Return the number of stored values as an integer.}
  \item{\code{PrintValues()}}{Print one value per line to the R console.}
}
}
\value{
\code{methods::new(DataType, size, value)} returns an Rcpp module object.
\code{Values()} returns a numeric vector, \code{Size()} an integer scalar,
and \code{PrintValues()} returns \code{NULL} invisibly.
}
\examples{
x <- methods::new(DataType, 3L, 1.5)
x$Size()
x$Values()
x$PrintValues()
empty <- methods::new(DataType, 0L, 0)
empty$Values()
}
