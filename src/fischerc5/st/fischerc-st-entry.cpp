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

#include "fischerc-st-entry.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overloads the to_string function for st_entry. ***
*** INPUT ARGS : @param entry The st_entry to make a string from. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A string representing the st_entry ***
********************************************************************/
string to_string(st_entry entry)
{
    stringstream outStream;
    outStream << setw(7) << entry.symbol << "|";
    outStream << right << setw(5) << to_string(entry.rflag) << "|";
    outStream << hex << setw(7) << to_string(entry.value) << "|";
    outStream << setw(5) << to_string(entry.eFlag);
    return outStream.str();
}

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
bool operator<(st_entry const& left, st_entry const& right)
{
    return left.symbol < right.symbol;
}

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
bool operator>(st_entry const& left, st_entry const& right)
{
    return left.symbol > right.symbol;
}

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
bool operator==(st_entry const& left, st_entry const& right)
{
    return left.symbol == right.symbol;
}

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
bool operator!=(st_entry const& left, st_entry const& right)
{
    return left.symbol != right.symbol;
}