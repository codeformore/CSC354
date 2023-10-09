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
    entry2.literal_name = "=C'A'";
    entry2.value = new uint8_t[1] {65};
    entry2.byte_length = 1;
    entry2.address = 1;
    lt.AppendNode(entry2);

    lt_entry entry3;
    entry3.literal_name = "=X'FF'";
    entry3.value = new uint8_t[1] {255};
    entry3.byte_length = 1;
    entry3.address = 2;
    lt.AppendNode(entry3);

    lt_entry entry4;
    entry4.literal_name = "=X'FF'";
    entry4.value = new uint8_t[1] {255};
    entry4.byte_length = 1;
    entry4.address = 2;
    lt.AppendNode(entry4);

    cout << "Printing literal table" << endl;

    lt.DisplayList();

    cout << "Finished testing literal table" << endl;

}