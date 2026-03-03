cmake_minimum_required(VERSION 3.20)
project(orix_companion_stage1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(orix_companion
    src/companion/calibration.cpp
    src/companion/protocol.cpp
)

target_include_directories(orix_companion PUBLIC include)

add_executable(companion_tests
    tests/test_companion.cpp
)

target_link_libraries(companion_tests PRIVATE orix_companion)

enable_testing()
add_test(NAME companion_tests COMMAND companion_tests)
