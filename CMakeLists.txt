cmake_minimum_required(VERSION 3.10)
project(DataStructuresAlgorithms C)

set(CMAKE_C_STANDARD 99)

# List of test sources (one for each data structure/algorithm)
set(TEST_SOURCES
    singly_linked_list_test.c
    doubly_linked_list_test.c
    circular_linked_list_test.c
    stack_array_test.c
    stack_pointer_test.c
    queue_array_test.c
    queue_pointer_test.c
    sorting_algorithms_test.c
    tree_traversal_test.c
    binary_search_tree_test.c
    avl_tree_test.c
    graph_traversal_test.c
    pattern_matching_test.c
)

# Create an executable for each test file
foreach(test_src ${TEST_SOURCES})
    string(REPLACE "_test.c" "" base_name ${test_src})
    add_executable(${base_name}_test ${test_src})
    add_test(NAME ${base_name}_test COMMAND ${base_name}_test)
endforeach()