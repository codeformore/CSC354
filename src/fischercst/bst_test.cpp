#include "bst.hpp"
#include <iostream>
using namespace std;

int main()
{

    cout << "\nTESTING BINARY SEARCH TREE FUNCTIONS" << endl;
    cout << "------------------------------------" << endl;

    BST_int testBST;

    //Insert some nodes into the tree.
    cout << "Inserting some nodes into the tree" << endl;
    testBST.InsertNode(50);
    testBST.InsertNode(25);
    testBST.InsertNode(75);
    testBST.InsertNode(10);
    testBST.InsertNode(30);
    testBST.InsertNode(60);
    testBST.InsertNode(80);
    testBST.Print(false); cout << endl << endl;

    //Test the printParenthetical function
    cout << "Testing the printParenthetical function" << endl;
    testBST.Print(true); cout << endl << endl;

    //Find the smallest and largest values in the tree.
    cout << "Testing findSmallest and findLargest functions" << endl;
    cout << "The smallest value in the tree is: " << testBST.FindSmallest() << endl;
    cout << "The largest value in the tree is: " << testBST.FindLargest() << endl << endl;

    // cout << "Testing searchNode function" << endl;
    // //Find 25 in the tree and print its parenthetical notation.
    // printParenthetical(searchNode(testBST, 25)); cout << endl;
    // //Attempt to find 13 in the tree and print if we get nullptr
    // if (!searchNode(testBST, 13))
    //     cout << "We got nullptr";
    // else
    //     cout << "We didn't get nullptr";
    // cout << endl << endl;

    // //Delete some nodes from the tree testing each case of deletion.
    // cout << "Testing deleteNode function" << endl;
    // removeNode(testBST, 80); //no subtrees
    // removeNode(testBST, 75); //left subtree
    // removeNode(testBST, 10); //no subtrees
    // removeNode(testBST, 25); //right subtree
    // removeNode(testBST, 50); //both subtrees
    // printAscending(testBST); cout << endl;

    cout << "--------------------------------" << endl;
    cout << "\tTESTING COMPLETE\n\n";

}