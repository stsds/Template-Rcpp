add_library(template STATIC)
add_subdirectory(data-units)
target_include_directories(template PUBLIC "${PROJECT_SOURCE_DIR}/inst/include")
set_target_properties(template PROPERTIES POSITION_INDEPENDENT_CODE ON)
