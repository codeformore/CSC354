#Binary Search Tree
add_library(bst)
target_sources(bst
    PRIVATE
        data_structures/bst.cpp
    PUBLIC
        data_structures/bst.hpp
)
target_include_directories(bst
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
)