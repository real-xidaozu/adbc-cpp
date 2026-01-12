cmake_minimum_required(VERSION 3.14)
project(adbc_cpp_test LANGUAGES CXX)

set(ADBC_TEST_CXX_STANDARD cxx_std_20)
set(ADBC_TEST_COMPILE_OPTIONS -Wall -Wextra -Wpedantic)


# Add adbc_cpp dependency first.
# We don't want includes below it interfere with minevo.
set(ADBC_CMAKE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..)

if(NOT TARGET adbc_cpp AND EXISTS ADBC_CMAKE_DIR)
    add_subdirectory(${ADBC_CMAKE_DIR})
endif()

file(GLOB_RECURSE ADBC_TEST_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# Add our executable target.
add_executable(adbc_cpp_test ${ADBC_TEST_SOURCES})

target_include_directories(adbc_cpp_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(adbc_cpp_test PRIVATE adbc_cpp)
