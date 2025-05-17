cmake_minimum_required(VERSION 3.10)
project(MatrixProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)

add_library(matrix_lib
    src/Matrix.cpp
    src/Matrix.h
    src/Entity.h
)

add_executable(main_exec src/main.cpp)
target_link_libraries(main_exec PRIVATE matrix_lib)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(runTests tests/test_matrix.cpp)
target_link_libraries(runTests PRIVATE matrix_lib gtest_main)

add_test(NAME runTests COMMAND runTests)


