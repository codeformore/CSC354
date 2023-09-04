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

#ifndef ST_HPP
#define ST_HPP
#include "bst.hpp"
#include <string>
using namespace std;

const unsigned int NUM_OF_CHAR_IN_SYMBOL = 5;

//Define Symbol Table Entry Struct
struct st_entry
{
    string symbol;
    int value;
    bool mFlag = false;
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

class ST
{
// private:
//     BST_st bst;

public:
    /********************************************************************
    *** FUNCTION Insert ***
    *********************************************************************
    *** DESCRIPTION : Inserts a symbol into the Symbol Table. ***
    *** INPUT ARGS : @param key The data to insert into the table. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void Insert(st_entry entry);

    /********************************************************************
    *** FUNCTION Lookup ***
    *********************************************************************
    *** DESCRIPTION : Looks up a symbol in the Symbol Table. ***
    *** INPUT ARGS : @param symbol The symbol to look up in the table. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return A bool determining if symbol was found. ***
    ********************************************************************/
    bool Lookup(char symbol[5], st_entry& entry);
};

#endif