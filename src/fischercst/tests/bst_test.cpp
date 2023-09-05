/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A simple test program for the binary search tree. ***
********************************************************************/

#include "fischerc-bst.hpp"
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

    //Attempt to find 13 in the tree and print if we get NULL
    cout << "Testing searchNode function" << endl;
    int data = 0;
    if (testBST.SearchNode(13, &data))
        cout << "We found 13";
    else
        cout << "We got nothing";
    cout << endl;
    //Attempt to find 10 in the tree and print if we get NULL
    if (testBST.SearchNode(10, &data))
        cout << "We found 10";
    else
        cout << "We got NULL";
    cout << endl << endl;

    //Delete some nodes from the tree testing each case of deletion.
    cout << "Testing deleteNode function" << endl;
    testBST.RemoveNode(80); //no subtrees
    testBST.RemoveNode(75); //left subtree
    testBST.RemoveNode(10); //no subtrees
    testBST.RemoveNode(25); //right subtree
    testBST.RemoveNode(50); //both subtrees
    testBST.Print(false); cout << endl;

    cout << "--------------------------------" << endl;
    cout << "\tTESTING COMPLETE\n\n";

}