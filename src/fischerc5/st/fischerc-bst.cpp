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

#include "fischerc-bst.hpp"
#include <iostream>
#include <fstream>
using namespace std;

/********************************************************************
*** FUNCTION BST ***
*********************************************************************
*** DESCRIPTION : Creates a new binary search tree. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> BST<T>::BST()
{
    root = nullptr;
}

/********************************************************************
*** FUNCTION ~BST ***
*********************************************************************
*** DESCRIPTION : Deallocates the current object ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> BST<T>::~BST()
{
    destroy(root);
}

/********************************************************************
*** FUNCTION insertNode ***
*********************************************************************
*** DESCRIPTION : Inserts a node with the given data into the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree.
                 @param key The data to insert into the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::insertNode(node*& root, T key)
{
    if (!root)
    {
        root = new node;
        root->data = key;
    }
    else
    {
        if (root->data > key)
            insertNode(root->left, key);
        else
            insertNode(root->right, key);
    }
}

/********************************************************************
*** FUNCTION removeNode ***
*********************************************************************
*** DESCRIPTION : Removes a node from the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree.
                 @param key The data to remove from the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::removeNode(node*& root, T key)
{
    if (!root)
        return;
    
    if (key < root->data)
        removeNode(root->left, key);
    else if (key > root->data)
        removeNode(root->right, key);
    else
    {
        if (!root->left && !root->right)
        {
            delete root;
            root = nullptr;
        }
        else if (!root->left && root->right)
        {
            node* dltPtr = root;
            root = root->right;
            delete dltPtr;
        }
        else if (root->left && !root->right)
        {
            node* dltPrt = root;
            root = root->left;
            delete dltPrt;
        }
        else
        {
            node* traversePtr = root->left;
            while (traversePtr->right)
                traversePtr = traversePtr->right;
            root->data = traversePtr->data;
            removeNode(root->left, traversePtr->data);
        }
    }
}

/********************************************************************
*** FUNCTION printAscending ***
*********************************************************************
*** DESCRIPTION : Prints the contents of the Binary Search Tree in ascending order. ***
*** INPUT ARGS : @param root The root of the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::printAscending(node* root)
{
    if(root != nullptr)
    { 
        printAscending(root->left);
        cout << to_string(root->data) << endl;
        printAscending(root->right);
    }
}

/********************************************************************
*** FUNCTION printParenthetical ***
*********************************************************************
*** DESCRIPTION : Prints the Binary Search Tree in parenthetical format. ***
*** INPUT ARGS : @param root The root of the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::printParenthetical(node* root)
{
    if (root != nullptr)
    {
        cout << to_string(root->data) << endl;
        if (root->left || root->right)
        {
            cout << "( ";
            printParenthetical(root->left);
            printParenthetical(root->right);
            cout << ") ";
        }
    }
}

/********************************************************************
*** FUNCTION dumpAscending ***
*********************************************************************
*** DESCRIPTION : Dumps the contents of the Binary Search Tree in ascending order. ***
*** INPUT ARGS : @param root The root of the tree.
                 @param outFile The file to print to. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::dumpAscending(node* root, ofstream& outFile)
{
    if(root != nullptr)
    { 
        dumpAscending(root->left, outFile);
        outFile << to_string(root->data) << endl;
        dumpAscending(root->right, outFile);
    }
}

/********************************************************************
*** FUNCTION searchNode ***
*********************************************************************
*** DESCRIPTION : Finds the given node in the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree.
                 @param key The value to search for. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A pointer to the node containing key or nullptr if not found. ***
********************************************************************/
template <typename T> typename BST<T>::node* BST<T>::searchNode(node* root, T key)
{
    if (!root)
        return nullptr;
    else if (root->data == key)
        return root;
    else if (key < root->data)
        return searchNode(root->left, key);
    else if (key > root->data)
        return searchNode(root->right, key);
    return nullptr;
}

/********************************************************************
*** FUNCTION findSmallest ***
*********************************************************************
*** DESCRIPTION : Returns the smallest value in the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return The smallest value in the Binary Search Tree. ***
********************************************************************/
template <typename T> T BST<T>::findSmallest(node* root)
{
    if (!root->left)
        return root->data;
    return findSmallest(root->left);
}

/********************************************************************
*** FUNCTION findLargest ***
*********************************************************************
*** DESCRIPTION : Returns the largest value in the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return The largest value in the Binary Search Tree. ***
********************************************************************/
template <typename T> T BST<T>::findLargest(node* root)
{
    if (!root->right)
        return root->data;
    return findLargest(root->right);
}

/********************************************************************
*** FUNCTION destroy ***
*********************************************************************
*** DESCRIPTION : Deallocates the Binary Search Tree. ***
*** INPUT ARGS : @param root The root of the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::destroy(node*& root)
{
    if (root != nullptr)
    {
        destroy(root->left);
        destroy(root->right);
        delete root;
        root = nullptr;
    }
}

/********************************************************************
*** FUNCTION InsertNode ***
*********************************************************************
*** DESCRIPTION : Inserts a node with the given data into the Binary Search Tree. ***
*** INPUT ARGS : @param key The data to insert into the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::InsertNode(T key)
{
    insertNode(root, key);
}

/********************************************************************
*** FUNCTION RemoveNode ***
*********************************************************************
*** DESCRIPTION : Removes a node from the Binary Search Tree. ***
*** INPUT ARGS : @param key The data to remove into the tree. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::RemoveNode(T key)
{
    removeNode(root, key);
}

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
template <typename T> void BST<T>::ReplaceNode(T insert_value, T delete_value)
{
    removeNode(root, delete_value);
    insertNode(root, insert_value);
}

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
template <typename T> void BST<T>::Print(bool parenthetical)
{
    if (parenthetical == true) printParenthetical(root);
    else printAscending(root);
}

/********************************************************************
*** FUNCTION Dump ***
*********************************************************************
*** DESCRIPTION : Dumps the BST to the given ofstream ***
*** INPUT ARGS : @param outFile The file to print to ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
template <typename T> void BST<T>::Dump(ofstream& outFile)
{
    dumpAscending(root, outFile);
}

/********************************************************************
*** FUNCTION SearchNode ***
*********************************************************************
*** DESCRIPTION : Finds the given node in the Binary Search Tree. ***
*** INPUT ARGS : @param key The value to search for. ***
*** OUTPUT ARGS : @param out The data found ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool determining if key found. ***
********************************************************************/
template <typename T> bool BST<T>::SearchNode(T key, T* out)
{
    node* node_found = searchNode(root, key);
    bool found = node_found != nullptr;
    if (found) *out = node_found->data;
    return found;
}

/********************************************************************
*** FUNCTION FindSmallest ***
*********************************************************************
*** DESCRIPTION : Returns the smallest value in the Binary Search Tree. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return The smallest value in the Binary Search Tree. ***
********************************************************************/
template <typename T> T BST<T>::FindSmallest()
{
    return findSmallest(root);
}

/********************************************************************
*** FUNCTION FindLargest ***
*********************************************************************
*** DESCRIPTION : Returns the largest value in the Binary Search Tree. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return The largest value in the Binary Search Tree. ***
********************************************************************/
template <typename T> T BST<T>::FindLargest()
{
    return findLargest(root);
}

//Explicit Installation of BST
template class BST<int>;
template class BST<st_entry>;