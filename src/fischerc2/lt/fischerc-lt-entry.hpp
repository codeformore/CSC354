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
using namespace std;

//Define Symbol Table Entry Struct
struct lt_entry
{
    string literal_name;
    unsigned int value;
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

/********************************************************************
*** FUNCTION operator== ***
*********************************************************************
*** DESCRIPTION : Overloads the operator == for lt_entry structs. ***
*** INPUT ARGS : @param left The left side of the ==
                 @param right The right side of the == ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left == right and false if left != right. ***
********************************************************************/
bool operator==(lt_entry const& left, lt_entry const& right);

/********************************************************************
*** FUNCTION operator!= ***
*********************************************************************
*** DESCRIPTION : Overloads the operator != for lt_entry structs. ***
*** INPUT ARGS : @param left The left side of the !=
                 @param right The right side of the != ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left != right and false if left == right. ***
********************************************************************/
bool operator!=(lt_entry const& left, lt_entry const& right);

#endif