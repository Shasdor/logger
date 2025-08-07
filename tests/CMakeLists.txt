
include(FetchContent)
FetchContent_Declare(
  googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

file(GLOB TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(logger_test ${TEST_SOURCES})

target_link_libraries(logger_test PRIVATE
  logger
  gtest
  gtest_main
)

include(GoogleTest)
gtest_discover_tests(logger_test)

