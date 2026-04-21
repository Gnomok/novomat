cmake_minimum_required(VERSION 3.15)
project(TicketMachine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/googletest)

# Server executable
add_executable(ticket_server
    server/server.cpp
    server/ticket_manager.cpp
)

target_link_libraries(ticket_server PRIVATE Threads::Threads)
target_include_directories(ticket_server PRIVATE ${CMAKE_SOURCE_DIR})

if (WIN32)
    target_link_libraries(ticket_server PRIVATE ws2_32)
endif()

# Client executable
add_executable(ticket_client
    client/client.cpp
)

target_link_libraries(ticket_client PRIVATE Threads::Threads)
target_include_directories(ticket_client PRIVATE ${CMAKE_SOURCE_DIR})

if (WIN32)
    target_link_libraries(ticket_client PRIVATE ws2_32)
endif()

# Tests
enable_testing()
add_executable(change_tests
    tests/test_change.cpp
    server/ticket_manager.cpp
)

target_link_libraries(change_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    Threads::Threads
)

target_include_directories(change_tests PRIVATE ${CMAKE_SOURCE_DIR})

add_test(NAME ChangeAlgorithmTests COMMAND change_tests)