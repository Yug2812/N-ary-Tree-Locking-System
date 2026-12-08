cmake_minimum_required(VERSION 3.16)

project(NaryTreeLockingSystem
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(locking_tree
    src/tree_node.cpp
    src/locking_tree.cpp
)

target_include_directories(locking_tree PUBLIC include)

add_executable(tree_locking_system src/main.cpp)
target_link_libraries(tree_locking_system PRIVATE locking_tree)

enable_testing()

add_executable(tree_locking_tests tests/test_lock.cpp)
target_link_libraries(tree_locking_tests PRIVATE locking_tree)

add_test(NAME LockingTreeTests COMMAND tree_locking_tests)
