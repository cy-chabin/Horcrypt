cmake_minimum_required(VERSION 4.2)

# for clangd (static analyzer) support
if(NOT DEFINED CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

project(Horcrypt)

add_executable(Horcrypt)
target_sources(Horcrypt
    PRIVATE
        src/main.cpp
)

add_library(Algebra INTERFACE)
target_sources(Algebra
    INTERFACE
        FILE_SET algebraHeaders
        TYPE HEADERS
        BASE_DIRS
            include
        FILES
            include/algebra.h

)

target_link_libraries(Horcrypt
    PRIVATE
        Algebra
)

target_compile_features(Horcrypt
    PRIVATE
        cxx_std_23
)

target_compile_options(Horcrypt
    PRIVATE
        -O2 -g
        -Wall -Wextra
        -Wconversion -Wshadow
        -Wsign-conversion
        -Wnull-dereference -Werror
)

add_subdirectory(external/googletest)

target_compile_features(gtest_main
    PUBLIC
        cxx_std_23
)

add_executable(TestAlgebra)
target_sources(TestAlgebra
    PRIVATE
        tests/test_fields.cpp
        tests/test_polynomials.cpp
        tests/test_power.cpp
)

add_library(TestUtils INTERFACE)
target_sources(TestUtils
    INTERFACE
        FILE_SET testUtilsHeaders
        TYPE HEADERS
        BASE_DIRS
            tests/include
        FILES
            tests/include/τconfig.h
            tests/include/properties.h
)

target_link_libraries(TestAlgebra
    PRIVATE
        Algebra
        gtest_main
        TestUtils
)

enable_testing()
add_test(
    NAME TestAlgebra
    COMMAND TestAlgebra
)

# because g++ modules don't support unicode filenames
function(disable_modules target)
  set_property(TARGET ${target} PROPERTY CXX_SCAN_FOR_MODULES OFF)
endfunction()

disable_modules(Horcrypt)
disable_modules(TestAlgebra)
