/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a symbol table ***
*** EXPORTED FUNCTIONALITY : 
********************************************************************/

#include "bst.hpp"
#include <iostream>
using namespace std;

string to_string(st_entry entry)
{
    return entry.symbol + "\t" + to_string(entry.value) + "\t" + to_string(entry.mFlag);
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
    return left.value < right.value;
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
    return left.value > right.value;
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
    return left.value == right.value;
}