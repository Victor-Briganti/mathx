include(GoogleTest)

add_executable(mathx_tests mathx_tests.cpp)
target_link_libraries(mathx_tests PRIVATE GTest::gtest_main mathx mathx_warnings)
gtest_discover_tests(
    mathx_tests
    DISCOVERY_MODE PRE_TEST
    PROPERTIES LABELS "test")
