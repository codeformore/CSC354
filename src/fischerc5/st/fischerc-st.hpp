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
#include "err.hpp"
#include <string>
#include <fstream>
using namespace std;

const unsigned int NUM_OF_CHAR_IN_SYMBOL = 5;

class ST
{
public:
    BST_st bst;

    /********************************************************************
    *** FUNCTION IsValidSymbol ***
    *********************************************************************
    *** DESCRIPTION : Determines if the symbol parsed is valid or not,
        and truncates symbol to significant portion. ***
    *** INPUT ARGS : @param symbolStr The symbol to parse.
                    @param line_num The current line number.
                    @param fileName The path to the current file. ***
    *** OUTPUT ARGS : @param symbol The significant part of the symbol. ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return err_t ***
    ********************************************************************/
    err_t IsValidSymbol(string symbolStr, string* symbol);

    /********************************************************************
    *** FUNCTION Insert ***
    *********************************************************************
    *** DESCRIPTION : Inserts a symbol into the Symbol Table. ***
    *** INPUT ARGS : @param key The data to insert into the table. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return err_t ***
    ********************************************************************/
    err_t Insert(st_entry entry);

    /********************************************************************
    *** FUNCTION Lookup ***
    *********************************************************************
    *** DESCRIPTION : Looks up a symbol in the Symbol Table. ***
    *** INPUT ARGS : @param symbol The symbol to look up in the table. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : @return bool determines if symbol is found ***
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

    /********************************************************************
    *** FUNCTION Dump ***
    *********************************************************************
    *** DESCRIPTION : Dumps the ST to the given ofstream ***
    *** INPUT ARGS : ofstream& outFile - The file to print to. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    void Dump(ofstream& outFile);
};

#endif