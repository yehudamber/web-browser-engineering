find_package(Boost 1.69 REQUIRED)
find_package(OpenSSL REQUIRED COMPONENTS SSL)

add_executable(browser main.cpp client-impl.cpp)
target_sources(browser PRIVATE FILE_SET CXX_MODULES FILES client.cppm display.cppm)
target_link_libraries(browser PRIVATE Boost::headers OpenSSL::SSL)
target_compile_definitions(browser PRIVATE RESOURCE_DIR="${CMAKE_SOURCE_DIR}/resources")
enable_cxx_warnings(browser)
