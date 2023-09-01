#include "bst.hpp"
#include <iostream>
using namespace std;

/**
 * Inserts a node with the given data into the Binary Search Tree.
 * @param root The root of the tree.
 * @param key The data to insert into the tree
 */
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

/**
 * Removes a node from the Binary Search Tree.
 * @param root The root of the tree.
 * @param key The data to remove from the tree.
 */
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

/**
 * Prints the contents of the Binary Search Tree in ascending order.
 * @param root The root of the tree.
 */
template <typename T> void BST<T>::printAscending(node* root)
{
    if(root != nullptr)
    { 
        printAscending(root->left);
        cout << root->data << "  ";
        printAscending(root->right);
    }
}

/**
 * Prints the Binary Search Tree in parenthetical format.
 * @param root The pointer to the root node.
 */
template <typename T> void BST<T>::printParenthetical(node* root)
{
    if (root != nullptr)
    {
        cout << root->data << " ";
        if (root->left || root->right)
        {
            cout << "( ";
            printParenthetical(root->left);
            printParenthetical(root->right);
            cout << ") ";
        }
    }
}

/**
 * Finds the given node in the Binary Search Tree.
 * @param root The pointer to the root node.
 * @param key The value to search for.
 * @return A pointer to the node containing key or nullptr if not found.
 */
template <typename T> typename BST<T>::node* BST<T>::searchNode(node* root, T key)
{
    if (!root)
        return nullptr;
    else if (root->data == key)
        return root;
    else if (key < root->data)
        searchNode(root->left, key);
    else if (key > root->data)
        searchNode(root->right, key);
}

/**
 * Returns the smallest value in the Binary Search Tree.
 * @param root The pointer to the root node.
 * @return The smallest value in the Binary Search Tree.
 */
template <typename T> T BST<T>::findSmallest(node* root)
{
    if (!root->left)
        return root->data;
    return findSmallest(root->left);
}

/**
 * Returns the largest value in the Binary Search Tree.
 * @param root The pointer to the root node.
 * @return The largest value in the Binary Search Tree.
 */
template <typename T> T BST<T>::findLargest(node* root)
{
    if (!root->right)
        return root->data;
    return findLargest(root->right);
}

/**
 * Inserts a node with the given data into the Binary Search Tree.
 * @param key The data to insert into the tree.
 */
template <typename T> void BST<T>::InsertNode(T key)
{
    insertNode(root, key);
}

/**
 * Removes a node from the Binary Search Tree.
 * @param key The data to remove from the tree.
 */
template <typename T> void BST<T>::RemoveNode(T key)
{
    removeNode(root, key);
}

/**
 * Replaces a node from the Binary Search Tree.
 * @param insert_value The data to insert into the tree.
 * @param delete_value The data to delete from the tree.
*/
template <typename T> void BST<T>::ReplaceNode(T insert_value, T delete_value)
{
    removeNode(root, delete_value);
    insertNode(root, insert_value);
}

/**
 * Prints the contents of the Binary Search Tree in ascending order or in parenthetical format.
 * @param parenthetical A bool that deicides if to print parenthetical or print ascending.
 */
template <typename T> void BST<T>::Print(bool parenthetical)
{
    if (parenthetical == true) printParenthetical(root);
    else printAscending(root);
}

/**
 * Finds the given node in the Binary Search Tree.
 * @param root The pointer to the root node.
 * @param key The value to search for.
 * @return A pointer to the node containing key or nullptr if not found.
 */
template <typename T> T BST<T>::SearchNode(T key)
{
    node* node_found = searchNode(root, key);
    T data = NULL;
    if (node_found != nullptr) data = node_found->data;
    return data;
}

/**
 * Returns the smallest value in the Binary Search Tree.
 * @return The smallest value in the Binary Search Tree.
 */
template <typename T> T BST<T>::FindSmallest()
{
    return findSmallest(root);
}

/**
 * Returns the largest value in the Binary Search Tree.
 * @return The largest value in the Binary Search Tree.
 */
template <typename T> T BST<T>::FindLargest()
{
    return findLargest(root);
}

//Explicit Installation of Template
typedef BST<int> BST_int;