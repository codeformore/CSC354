/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a literal table entry ***
*** EXPORTED FUNCTIONALITY : 
* to_string - An overload of the to_string method for ll
* Overloaded operators: <, >, ==, and !=
********************************************************************/

#ifndef _LT_ENTRY_H
#define _LT_ENTRY_H

#include <string>
#include <cstdint> //for uint8_t
using namespace std;

//Define Symbol Table Entry Struct
struct lt_entry
{
    string literal_name;
    string value;
    int byte_length;
    int address;
};

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overloads the to_string function for lt_entry. ***
*** INPUT ARGS : @param entry The lt_entry to make a string from. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A string representing the lt_entry ***
********************************************************************/
string to_string(lt_entry entry);

#endif