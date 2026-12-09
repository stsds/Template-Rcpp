library(Template)

# Exercise the installed package and registered native module, offline.
x <- methods::new(DataType, 3L, 1.5)
stopifnot(identical(x$Size(), 3L))
stopifnot(identical(x$Values(), rep(1.5, 3L)))
stopifnot(identical(capture.output(x$PrintValues()), rep("1.5", 3L)))
copy <- x$Values()
copy[1L] <- 99
stopifnot(identical(x$Values(), rep(1.5, 3L)))
stopifnot(identical(methods::new(DataType, 2, -2.25)$Values(), rep(-2.25, 2)))

empty <- methods::new(DataType, 0L, 0)
stopifnot(identical(empty$Size(), 0L), identical(empty$Values(), numeric()))
stopifnot(identical(capture.output(empty$PrintValues()), character()))

expect_error <- function(expr, pattern = NULL) {
    error <- tryCatch({force(expr); NULL}, error = identity)
    stopifnot(inherits(error, "error"))
    if (!is.null(pattern)) {
        stopifnot(grepl(pattern, conditionMessage(error), fixed = TRUE))
    }
}
for (size in c(-1, 0.5, NA_real_, NaN, Inf, -Inf, .Machine$integer.max + 1)) {
    expect_error(methods::new(DataType, size, 1), "size must be")
}
for (value in c(NA_real_, NaN, Inf, -Inf, 1e100, -1e100)) {
    expect_error(methods::new(DataType, 1, value), "value must be")
}
expect_error(methods::new(DataType, numeric(), 1))
expect_error(methods::new(DataType, c(1, 2), 1))
expect_error(methods::new(DataType, 1, numeric()))
expect_error(methods::new(DataType, 1, c(1, 2)))

# Initialization must disable unregistered symbol lookup on every platform.
dll <- getLoadedDLLs()[["Template"]]
stopifnot(!dll[["dynamicLookup"]])
registered <- getDLLRegisteredRoutines(dll)$.Call
stopifnot("_rcpp_module_boot_DataTypeTest" %in% names(registered))
stopifnot(registered[["_rcpp_module_boot_DataTypeTest"]]$numParameters == 0L)
