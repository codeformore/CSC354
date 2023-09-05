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
#include "fischerc-st-entry.hpp"
#include <iostream>
using namespace std;

int main()
{

    cout << "\nTESTING BINARY SEARCH TREE FUNCTIONS" << endl;
    cout << "------------------------------------" << endl;

    BST_st testBST;

    //Insert some nodes into the tree.
    cout << "Inserting some nodes into the tree" << endl;
    st_entry entry;
    entry.symbol = "ABCDE";
    entry.rflag = true;
    entry.value = 50;
    testBST.InsertNode(entry);

    entry.symbol = "A1111";
    entry.rflag = false;
    entry.value = 25;
    testBST.InsertNode(entry);

    entry.symbol = "C1111";
    entry.rflag = true;
    entry.value = 10;
    testBST.InsertNode(entry);

    entry.symbol = "B1111";
    entry.rflag = false;
    entry.value = 75;
    testBST.InsertNode(entry);

    entry.symbol = "E1111";
    entry.rflag = true;
    entry.value = 60;
    testBST.InsertNode(entry);

    entry.symbol = "F1111";
    entry.rflag = true;
    entry.value = 80;
    testBST.InsertNode(entry);

    entry.symbol = "D1111";
    entry.rflag = true;
    entry.value = 30;
    testBST.InsertNode(entry);
    testBST.Print(false); cout << endl << endl;

    //Test the printParenthetical function
    cout << "Testing the printParenthetical function" << endl;
    testBST.Print(true); cout << endl << endl;

    //Find the smallest and largest values in the tree.
    cout << "Testing findSmallest and findLargest functions" << endl;
    cout << "The smallest value in the tree is: " << to_string(testBST.FindSmallest()) << endl;
    cout << "The largest value in the tree is: " << to_string(testBST.FindLargest()) << endl << endl;

    //Attempt to find C1111 and B1111
    cout << "Testing searchNode function" << endl;
    st_entry data;
    data.symbol = "NNNNN";
    data.rflag = false;
    data.value = 0;

    entry.symbol = "C1111";
    entry.rflag = false;
    entry.value = 70;
    if (testBST.SearchNode(entry, &data))
    {
        cout << "We found C1111" << endl;
        cout << to_string(data);
    }
    else
        cout << "We got nothing";
    cout << endl;

    entry.symbol = "B1111";
    entry.rflag = false;
    entry.value = 70;
    if (testBST.SearchNode(entry, &data))
    {
        cout << "We found B1111" << endl;
        cout << to_string(data);
    }
    else
        cout << "We got NULL";
    cout << endl << endl;

    //Delete some nodes from the tree testing each case of deletion.
    cout << "Testing deleteNode function" << endl;

    entry.symbol = "D1111";
    entry.rflag = true;
    entry.value = 30;
    testBST.RemoveNode(entry);

    entry.symbol = "B1111";
    entry.rflag = false;
    entry.value = 75;
    testBST.RemoveNode(entry);

    entry.symbol = "B1111";
    entry.rflag = false;
    entry.value = 75;
    testBST.RemoveNode(entry);

    entry.symbol = "A1111";
    entry.rflag = false;
    entry.value = 25;
    testBST.RemoveNode(entry);

    entry.symbol = "ABCDE";
    entry.rflag = true;
    entry.value = 50;
    testBST.RemoveNode(entry);
    testBST.Print(false); cout << endl;

    cout << "--------------------------------" << endl;
    cout << "\tTESTING COMPLETE\n\n";

}