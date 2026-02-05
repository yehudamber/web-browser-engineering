cmake_minimum_required(VERSION 4.1)

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
set(CMAKE_CXX_EXTENSIONS OFF) # Clang fails if we don't set it here

project(web-browser-engineering LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_MODULE_STD ON)

include(CTest)
include(cmake/warnings.cmake)

add_subdirectory(libs)
add_subdirectory(src)

if (BUILD_TESTING)
    set(BOOST_UT_DISABLE_MODULE OFF)
    add_subdirectory(external/boost.ut)

    add_subdirectory(tests)
endif()
