cmake_minimum_required(VERSION 3.13)

project(hazy-lang LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)

add_executable(hazy ${SOURCE_FILES})

enable_testing()
add_test(
  NAME smoke_tests
  COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_tests.sh $<TARGET_FILE:hazy>
)
