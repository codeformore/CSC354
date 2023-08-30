#include "bst.hpp"
#include <iostream>
using namespace std;

/**
 * Inserts a node with the given data into the Binary Search Tree.
 * @param root The root of the tree.
 * @param key The data to insert into the tree
 */
void insertNode(node*& root, int key)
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
void removeNode(node*& root, int key)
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
void printAscending(node* root)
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
void printParenthetical(node* root)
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
node* searchNode(node* root, int key)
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
int findSmallest(node* root)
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
int findLargest(node* root)
{
    if (!root->right)
        return root->data;
    return findLargest(root->right);
}