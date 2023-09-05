/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A simple test program for the symbol table. ***
********************************************************************/

#include "st.hpp"
#include <iostream>
using namespace std;

int main()
{
    cout << "\nTESTING BINARY SEARCH TREE FUNCTIONS" << endl;
    cout << "------------------------------------" << endl;

    ST testST;

    //Insert some symbols into the tree.
    testST.Insert({"ABCDEFG", true, 30});
    testST.Insert({"A111111", false, 60});
    testST.Insert({"A2222", false, 20});
    testST.Insert({"A444", true, 40});
    testST.Insert({"A000", false, 90});
    testST.Insert({"A333", true, 80});

    //Traverse the tree
    testST.Traverse(); cout << endl << endl;

    //Test the lookup
    st_entry data = {"NNNNN"};

    if (testST.Lookup("ABCDE", &data))
        cout << "Found: " << to_string(data) << endl;
    else
        cout << "NOT FOUND" << endl;
    
    if (testST.Lookup("A444", &data))
        cout << "Found: " << to_string(data) << endl;
    else
        cout << "NOT FOUND" << endl;
    
    if (testST.Lookup("NNNNN", &data))
        cout << "Found: " << to_string(data) << endl;
    else
        cout << "NOT FOUND" << endl;
    
    cout << "--------------------------------" << endl;
    cout << "\tTESTING COMPLETE\n\n";
}