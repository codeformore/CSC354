/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a Binary Search Tree template class. The
data type to be used must have the following operators available:
=, <, >, ==. ***
*** EXPORTED FUNCTIONALITY : 
* Insert Node - Inserts a node with the given data into the Binary Search Tree.
* Remove Node - Removes a node from the Binary Search Tree.
* Replace Node - Replaces a node from the Binary Search Tree.
* Print - Prints the contents of the Binary Search Tree in 
          ascending order or in parenthetical format.
* SearchNode - Finds the given node in the Binary Search Tree.
* Find Smallest - Returns the smallest value in the Binary Search Tree.
* Find Largest - Returns the largest value in the Binary Search Tree.
********************************************************************/

#ifndef _BST_H
#define _BST_H
#include "fischerc-st-entry.hpp"

template <typename T> class BST 
{
private:
    struct node
    {
        T data;
        node* left = nullptr;
        node* right = nullptr;
    };
    node* root;

    void insertNode(node*& root, T key);
    void removeNode(node*& root, T key);
    void printAscending(node* root);
    void printParenthetical(node* root);
    void dumpAscending(node* root, ofstream& outFile);
    node* searchNode(node* root, T key);
    T findSmallest(node* root);
    T findLargest(node* root);
    void destroy(node*& root);

public:
    /********************************************************************
    *** FUNCTION BST ***
    *********************************************************************
    *** DESCRIPTION : Creates a new binary search tree. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    BST();

    /********************************************************************
    *** FUNCTION ~BST ***
    *********************************************************************
    *** DESCRIPTION : Deallocates the current object ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    ~BST();

    /********************************************************************
    *** FUNCTION InsertNode ***
    *********************************************************************
    *** DESCRIPTION : Inserts a node with the given data into the Binary Search Tree. ***
    *** INPUT ARGS : @param key The data to insert into the tree. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void InsertNode(T key);

    /********************************************************************
    *** FUNCTION RemoveNode ***
    *********************************************************************
    *** DESCRIPTION : Removes a node from the Binary Search Tree. ***
    *** INPUT ARGS : @param key The data to remove into the tree. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void RemoveNode(T key);

    /********************************************************************
    *** FUNCTION ReplaceNode ***
    *********************************************************************
    *** DESCRIPTION : Replaces a node from the Binary Search Tree. ***
    *** INPUT ARGS : @param insert_value The data to insert into the tree.
                    @param delete_value The data to delete from the tree. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void ReplaceNode(T insert_value, T delete_value);

    /********************************************************************
    *** FUNCTION Print ***
    *********************************************************************
    *** DESCRIPTION : Prints the contents of the Binary Search Tree in 
                    ascending order or in parenthetical format. ***
    *** INPUT ARGS : @param parenthetical A bool that deicides if to print parenthetical or print ascending. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void Print(bool parenthetical);

    /********************************************************************
    *** FUNCTION Dump ***
    *********************************************************************
    *** DESCRIPTION : Dumps the BST to the given ofstream ***
    *** INPUT ARGS : @param outFile The file to print to ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void Dump(ofstream& outFile);

    /********************************************************************
    *** FUNCTION SearchNode ***
    *********************************************************************
    *** DESCRIPTION : Finds the given node in the Binary Search Tree. ***
    *** INPUT ARGS : @param key The value to search for. ***
    *** OUTPUT ARGS : @param out The data found ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return A bool determining if key found. ***
    ********************************************************************/
    bool SearchNode(T key, T* out);

    /********************************************************************
    *** FUNCTION FindSmallest ***
    *********************************************************************
    *** DESCRIPTION : Returns the smallest value in the Binary Search Tree. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return The smallest value in the Binary Search Tree. ***
    ********************************************************************/
    T FindSmallest();

    /********************************************************************
    *** FUNCTION FindLargest ***
    *********************************************************************
    *** DESCRIPTION : Returns the largest value in the Binary Search Tree. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return The largest value in the Binary Search Tree. ***
    ********************************************************************/
    T FindLargest();
};

//Type definitions for template installations
typedef BST<int> BST_int;
typedef BST<st_entry> BST_st;

#endif