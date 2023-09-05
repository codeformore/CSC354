/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a symbol table ***
*** EXPORTED FUNCTIONALITY : 
* Insert - Inserts a symbol into the Symbol Table
* Lookup - Looks up a symbol in the Symbol Table
* Traverse - Prints an in-order traversal of the Symbol Table
********************************************************************/

#ifndef _ST_HPP
#define _ST_HPP
#include "fischerc-st-entry.hpp"
#include "fischerc-bst.hpp"
#include <string>
using namespace std;

const unsigned int NUM_OF_CHAR_IN_SYMBOL = 5;

class ST
{
public:
    BST_st bst;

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
    bool Lookup(string symbol, st_entry* entry);

    /********************************************************************
    *** FUNCTION Traverse ***
    *********************************************************************
    *** DESCRIPTION : Traverses and prints the symbol table. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void Traverse();
};

#endif