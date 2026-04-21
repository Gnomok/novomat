cmake_minimum_required(VERSION 3.15)
project(LogAnalyzer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/googletest)

# Core library
add_library(log_core
    src/log_entry.cpp
    src/log_parser.cpp
    src/query_engine.cpp
)

target_include_directories(log_core PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
)

# Main executable
add_executable(log_analyzer
    src/main.cpp
)

target_link_libraries(log_analyzer log_core)
target_include_directories(log_analyzer PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Tests
enable_testing()
add_executable(log_parser_tests
    tests/test_parser.cpp
)

add_executable(log_query_tests
    tests/test_query.cpp
)

target_link_libraries(log_parser_tests
    log_core
    GTest::gtest
    GTest::gtest_main
)

target_link_libraries(log_query_tests
    log_core
    GTest::gtest
    GTest::gtest_main
)

target_include_directories(log_parser_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(log_query_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME LogParserTests COMMAND log_parser_tests)
add_test(NAME LogQueryTests COMMAND log_query_tests)