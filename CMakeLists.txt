cmake_minimum_required(VERSION 3.15)  # ważne: >= 3.15
project(MatrixProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)

# Wymuś dynamiczny runtime (/MD lub /MDd)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

# Matrix library
add_library(matrix_lib
    src/Matrix.cpp
)
target_include_directories(matrix_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Main executable
add_executable(main_exec src/main.cpp)
target_link_libraries(main_exec PRIVATE matrix_lib)

# GTest
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Test executable
add_executable(matrix_tests tests/test_matrix.cpp)
target_link_libraries(matrix_tests PRIVATE matrix_lib gtest gtest_main)
target_include_directories(matrix_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# include(GoogleTest)
# gtest_discover_tests(matrix_tests)
add_test(NAME MatrixTest COMMAND matrix_tests)