# Binary Search Tree Test
add_executable(bst_test data_structures/bst_test.cpp)
target_link_libraries(bst_test bst)
add_test(
  NAME
    bst_test
  COMMAND
    bst_test
)