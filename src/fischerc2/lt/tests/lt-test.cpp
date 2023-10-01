/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Tests the literal table functionality ***
********************************************************************/

#include "fischerc-lt.hpp"
#include <iostream>
using namespace std;

int main()
{

    cout << "Creating literal table" << endl;

    LT lt;

    lt_entry entry1;
    entry1.literal_name = "=X'0011'";
    entry1.value = new uint8_t[2] {0, 17};
    entry1.byte_length = 2;
    entry1.address = 0;
    lt.AppendNode(entry1);

    lt_entry entry2;
    entry1.literal_name = "=C'A'";
    entry1.value = new uint8_t[1] {65};
    entry1.byte_length = 1;
    entry1.address = 1;
    lt.AppendNode(entry1);

    lt_entry entry3;
    entry1.literal_name = "=X'FF'";
    entry1.value = new uint8_t[1] {255};
    entry1.byte_length = 1;
    entry1.address = 2;
    lt.AppendNode(entry1);

    cout << "Printing literal table" << endl;

    lt.DisplayList();

    cout << "Finished testing literal table" << endl;

}