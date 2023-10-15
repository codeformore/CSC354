/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a literal table entry ***
*** EXPORTED FUNCTIONALITY : 
* to_string - An overload of the to_string method for lt-entry
* Overloaded operators: <, >, ==, and !=
********************************************************************/

#include "fischerc-lt-entry.hpp"

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overloads the to_string function for lt_entry. ***
*** INPUT ARGS : @param entry The lt_entry to make a string from. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A string representing the lt_entry ***
********************************************************************/
string to_string(lt_entry entry)
{
    string output = "";
    output += entry.literal_name;
    output.resize(16, ' ');
    output += "\t" + to_string(entry.byte_length) + "\t";
    output += to_string(entry.address) + "\t"; 
    for (int i = 0; i < entry.byte_length; i++)
    {
        output += hexmap[(entry.value[i] & 0xF0) >> 4];
        output += hexmap[(entry.value[i] & 0x0F)];
    }
    return output;
}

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
bool operator==(lt_entry const& left, lt_entry const& right)
{
    return left.value == right.value;
}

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
bool operator!=(lt_entry const& left, lt_entry const& right)
{
    return left.value != right.value;
}