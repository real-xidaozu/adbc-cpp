cmake_minimum_required(VERSION 3.14)
project(adbc_cpp LANGUAGES CXX)

set(ADBC_CXX_STANDARD cxx_std_20)
set(ADBC_COMPILE_OPTIONS -Wall -Wextra -Wpedantic)

# Find required packages.
find_package(Arrow REQUIRED)
find_package(AdbcDriverManager REQUIRED)

# Glob source files.
file(GLOB_RECURSE ADBC_LIBRARY_SOURCE_FILES src/adbc-cpp/*.cpp)

# Setup ABDC library.
if (ADBC_BUILD_STATIC)
    add_library(adbc_cpp STATIC ${ADBC_LIBRARY_SOURCE_FILES})
else()
    add_library(adbc_cpp SHARED ${ADBC_LIBRARY_SOURCE_FILES})
endif()

# target_include_directories(adbc_cpp PUBLIC "/opt/arrow-adbc-1.10.0/include")
target_include_directories(adbc_cpp PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>"
    "$<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>")

target_compile_features(adbc_cpp PUBLIC ${ARROW_CORE_CXX_STANDARD})
target_compile_options(adbc_cpp PRIVATE ${ARROW_CORE_COMPILE_OPTIONS})

if (ADBC_BUILD_STATIC)
    target_link_libraries(adbc_cpp PUBLIC Arrow::arrow_static AdbcDriverManager::adbc_driver_manager_static)
else()
    target_link_libraries(adbc_cpp PUBLIC Arrow::arrow_shared AdbcDriverManager::adbc_driver_manager_shared)
endif()

# Install adbc_cpp target (library).
install(TARGETS adbc_cpp
        LIBRARY DESTINATION ${CMAKE_INSTALL_DIR})

# Install adbc_cpp headers.
install(DIRECTORY   ${CMAKE_CURRENT_LIST_DIR}/src/
		DESTINATION "include"
		FILES_MATCHING PATTERN "*.hpp")

# Add unit tests.
if(ADBC_BUILD_TESTS)
	add_subdirectory(test)
endif()
