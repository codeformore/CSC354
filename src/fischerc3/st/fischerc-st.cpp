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

#include "fischerc-st.hpp"
#include "fischerc-st-entry.hpp"
#include "fischerc-bst.hpp"
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;

/********************************************************************
*** FUNCTION Insert ***
*********************************************************************
*** DESCRIPTION : Inserts a symbol into the Symbol Table. ***
*** INPUT ARGS : @param key The data to insert into the table. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
void ST::Insert(st_entry entry)
{
    if (entry.symbol.length() > 5)
        entry.symbol = entry.symbol.substr(0,5);
    transform(entry.symbol.begin(), entry.symbol.end(), entry.symbol.begin(), [](unsigned char c){ return std::tolower(c); });
    st_entry data;
    if (bst.SearchNode(entry, &data))
    {
        entry.eFlag = true;
        bst.ReplaceNode(entry, data);
    }
    else
        bst.InsertNode(entry);
}

/********************************************************************
*** FUNCTION Lookup ***
*********************************************************************
*** DESCRIPTION : Looks up a symbol in the Symbol Table. ***
*** INPUT ARGS : @param symbol The symbol to look up in the table. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool determining if symbol was found. ***
********************************************************************/
bool ST::Lookup(string symbol, st_entry* entry)
{
    if (symbol.length() > 5)
        symbol = symbol.substr(0,5);
    transform(symbol.begin(), symbol.end(), symbol.begin(), [](unsigned char c){ return std::tolower(c); });
    st_entry key;
    key.symbol = symbol;
    return bst.SearchNode(key, entry);
}

/********************************************************************
*** FUNCTION Traverse ***
*********************************************************************
*** DESCRIPTION : Traverses and prints the symbol table. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
void ST::Traverse()
{
    bst.Print(false);
}
