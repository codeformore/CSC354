/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A simple test program for the binary search tree. ***
********************************************************************/

#include "bst.hpp"
#include "st_entry.hpp"
#include <iostream>
using namespace std;

int main()
{

    cout << "\nTESTING BINARY SEARCH TREE FUNCTIONS" << endl;
    cout << "------------------------------------" << endl;

    BST_st testBST;

    //Insert some nodes into the tree.
    cout << "Inserting some nodes into the tree" << endl;
    testBST.InsertNode({"ABCDE", true, 50});
    testBST.InsertNode({"A1111", false, 25});
    testBST.InsertNode({"C1111", true, 10});
    testBST.InsertNode({"B1111", false, 75});
    testBST.InsertNode({"E1111", true, 60});
    testBST.InsertNode({"F1111", true, 80});
    testBST.InsertNode({"D1111", true, 30});
    testBST.Print(false); cout << endl << endl;

    //Test the printParenthetical function
    cout << "Testing the printParenthetical function" << endl;
    testBST.Print(true); cout << endl << endl;

    //Find the smallest and largest values in the tree.
    cout << "Testing findSmallest and findLargest functions" << endl;
    cout << "The smallest value in the tree is: " << to_string(testBST.FindSmallest()) << endl;
    cout << "The largest value in the tree is: " << to_string(testBST.FindLargest()) << endl << endl;

    //Attempt to find 13 in the tree and print if we get NULL
    cout << "Testing searchNode function" << endl;
    st_entry data = {"NNNNN", false, 0};
    if (testBST.SearchNode({"C1111", false, 70}, &data))
    {
        cout << "We found 13" << endl;
        cout << to_string(data);
    }
    else
        cout << "We got nothing";
    cout << endl;
    //Attempt to find 10 in the tree and print if we get NULL
    if (testBST.SearchNode({"B1111", false, 70}, &data))
    {
        cout << "We found 10" << endl;
        cout << to_string(data);
    }
    else
        cout << "We got NULL";
    cout << endl << endl;

    //Delete some nodes from the tree testing each case of deletion.
    cout << "Testing deleteNode function" << endl;
    testBST.RemoveNode({"D1111", true, 30});
    testBST.RemoveNode({"C1111", true, 10});
    testBST.RemoveNode({"B1111", false, 75});
    testBST.RemoveNode({"A1111", false, 25});
    testBST.RemoveNode({"ABCDE", true, 50});
    testBST.Print(false); cout << endl;

    cout << "--------------------------------" << endl;
    cout << "\tTESTING COMPLETE\n\n";

}