cmake_minimum_required(VERSION 3.15) 
project(MatrixProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

add_library(matrix_lib
    src/Matrix.cpp
)
target_include_directories(matrix_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)


add_executable(main_exec
    src/main.cpp
    src/MatrixCalculatorWindow.cpp
    src/Pipeline.cpp
    src/MatrixAddition.cpp
    src/MatrixMultiplication.cpp
    src/MatrixSubtraction.cpp
    src/MatrixTranspose.cpp
    src/Entity.cpp 
)

target_include_directories(main_exec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(main_exec PRIVATE matrix_lib)


find_package(Threads REQUIRED)
target_link_libraries(main_exec PRIVATE Threads::Threads)


include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(matrix_tests tests/test_matrix.cpp)
target_link_libraries(matrix_tests PRIVATE matrix_lib gtest gtest_main)
target_include_directories(matrix_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_test(NAME MatrixTest COMMAND matrix_tests)