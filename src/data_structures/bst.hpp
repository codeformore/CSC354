#ifndef BST_H
#define BST_H

template <typename T> class BST 
{
private:
    struct node
    {
        T data;
        node* left = nullptr;
        node* right = nullptr;
    };
    node* root = nullptr;

    /**
     * Inserts a node with the given data into the Binary Search Tree.
     * @param root The root of the tree.
     * @param key The data to insert into the tree.
     */
    void insertNode(node*& root, T key);

    /**
     * Removes a node from the Binary Search Tree.
     * @param root The root of the tree.
     * @param key The data to remove from the tree.
     */
    void removeNode(node*& root, T key);

    /**
     * Prints the contents of the Binary Search Tree in ascending order.
     * @param root The root of the tree.
     */
    void printAscending(node* root);

    /**
     * Prints the Binary Search Tree in parenthetical format.
     * @param root The pointer to the root node.
     */
    void printParenthetical(node* root);

    /**
     * Finds the given node in the Binary Search Tree.
     * @param root The pointer to the root node.
     * @param key The value to search for.
     * @return A pointer to the node containing key or nullptr if not found.
     */
    node* searchNode(node* root, T key);

    /**
     * Returns the smallest value in the Binary Search Tree.
     * @param root The pointer to the root node.
     * @return The smallest value in the Binary Search Tree.
     */
    T findSmallest(node* root);

    /**
     * Returns the largest value in the Binary Search Tree.
     * @param root The pointer to the root node.
     * @return The largest value in the Binary Search Tree.
     */
    T findLargest(node* root);

public:
    /**
     * Inserts a node with the given data into the Binary Search Tree.
     * @param key The data to insert into the tree.
     */
    void insertNode(T key);

    /**
     * Removes a node from the Binary Search Tree.
     * @param key The data to remove from the tree.
     */
    void removeNode(T key);

    /**
     * Prints the contents of the Binary Search Tree in ascending order.
     */
    void printAscending();

    /**
     * Prints the Binary Search Tree in parenthetical format.
     */
    void printParenthetical();

    // /**
    //  * Finds the given node in the Binary Search Tree.
    //  * @param root The pointer to the root node.
    //  * @param key The value to search for.
    //  * @return A pointer to the node containing key or nullptr if not found.
    //  */
    // node* searchNode(T key);

    /**
     * Returns the smallest value in the Binary Search Tree.
     * @return The smallest value in the Binary Search Tree.
     */
    T findSmallest();

    /**
     * Returns the largest value in the Binary Search Tree.
     * @return The largest value in the Binary Search Tree.
     */
    T findLargest();
};
#endif