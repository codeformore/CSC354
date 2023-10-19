/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a symbol table entry ***
*** EXPORTED FUNCTIONALITY : 
* to_string - An overload of the to_string method for st_entry
* Overloaded operators: <, >, ==, and !=
********************************************************************/

#ifndef _ST_ENTRY_H
#define _ST_ENTRY_H

#include <string>
using namespace std;

//Define Symbol Table Entry Struct
struct st_entry
{
    string symbol;
    bool rflag = false;
    int value = 0;
    bool eFlag = false;
};

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overloads the to_string function for st_entry. ***
*** INPUT ARGS : @param entry The st_entry to make a string from. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A string representing the st_entry ***
********************************************************************/
string to_string(st_entry entry);

/********************************************************************
*** FUNCTION operator< ***
*********************************************************************
*** DESCRIPTION : Overloads the operator < for st_entry structs. ***
*** INPUT ARGS : @param left The left side of the <
                 @param right The right side of the < ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left < right and false if left >= right. ***
********************************************************************/
bool operator<(st_entry const& left, st_entry const& right);

/********************************************************************
*** FUNCTION operator> ***
*********************************************************************
*** DESCRIPTION : Overloads the operator > for st_entry structs. ***
*** INPUT ARGS : @param left The left side of the >
                 @param right The right side of the > ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left > right and false if left <= right. ***
********************************************************************/
bool operator>(st_entry const& left, st_entry const& right);

/********************************************************************
*** FUNCTION operator== ***
*********************************************************************
*** DESCRIPTION : Overloads the operator == for st_entry structs. ***
*** INPUT ARGS : @param left The left side of the ==
                 @param right The right side of the == ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left == right and false if left != right. ***
********************************************************************/
bool operator==(st_entry const& left, st_entry const& right);

/********************************************************************
*** FUNCTION operator!= ***
*********************************************************************
*** DESCRIPTION : Overloads the operator != for st_entry structs. ***
*** INPUT ARGS : @param left The left side of the !=
                 @param right The right side of the != ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return true if left != right and false if left == right. ***
********************************************************************/
bool operator==(st_entry const& left, st_entry const& right);

#endif