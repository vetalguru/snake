find_package(GTest REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Test REQUIRED)
include(GoogleTest)

add_executable(snake_tests
    game_test.cpp
    main.cpp
    window_test.cpp)
target_link_libraries(snake_tests PRIVATE snake_core GTest::gtest Qt${QT_VERSION_MAJOR}::Test)
gtest_discover_tests(snake_tests)
