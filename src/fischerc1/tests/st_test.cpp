/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A simple test program for the symbol table. ***
********************************************************************/

#include "fischerc-st.hpp"
#include <iostream>
using namespace std;

int main()
{
    cout << "\nTESTING BINARY SEARCH TREE FUNCTIONS" << endl;
    cout << "------------------------------------" << endl;

    ST testST;

    //Insert some symbols into the tree.
    st_entry entry;
    
    entry.symbol = "ABCDEFG";
    entry.rflag = true;
    entry.value = 30;
    testST.Insert(entry);

    entry.symbol = "A111111";
    entry.rflag = false;
    entry.value = 60;
    testST.Insert(entry);

    entry.symbol = "A2222";
    entry.rflag = false;
    entry.value = 20;
    testST.Insert(entry);

    entry.symbol = "A444";
    entry.rflag = true;
    entry.value = 40;
    testST.Insert(entry);

    entry.symbol = "A000";
    entry.rflag = false;
    entry.value = 90;
    testST.Insert(entry);

    entry.symbol = "A333";
    entry.rflag = true;
    entry.value = 80;
    testST.Insert(entry);

    //Traverse the tree
    testST.Traverse(); cout << endl << endl;

    //Test the lookup
    st_entry data;
    data.symbol = "NNNNN";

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