cmake_minimum_required(VERSION 3.15)
project(BlueprintAutoLayout)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM gtkmm-3.0)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/googletest)

# Core library
add_library(blueprint_core
    src/graph.cpp
    src/layout_algorithm.cpp
    src/json_handler.cpp
)

target_include_directories(blueprint_core PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
)

# Visualizer (only if GTK found)
if(GTKMM_FOUND)
    add_executable(blueprint_visualizer
        src/main.cpp
        src/visualizer.cpp
    )
    
    target_link_libraries(blueprint_visualizer 
        blueprint_core
        ${GTKMM_LIBRARIES}
    )
    
    target_include_directories(blueprint_visualizer PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${GTKMM_INCLUDE_DIRS}
    )
    
    target_compile_options(blueprint_visualizer PRIVATE ${GTKMM_CFLAGS_OTHER})
else()
    message(WARNING "GTK not found, GUI will not be built")
endif()

# Tests
enable_testing()
add_executable(layout_tests
    tests/test_layout.cpp
)

target_link_libraries(layout_tests
    blueprint_core
    GTest::gtest
    GTest::gtest_main
)

target_include_directories(layout_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME LayoutTests COMMAND layout_tests)