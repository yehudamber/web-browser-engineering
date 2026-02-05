add_executable(stream-test stream-test.cpp)
target_link_libraries(stream-test PRIVATE Socket Boost::ut_module)

add_test(NAME socket-stream-test COMMAND stream-test)
