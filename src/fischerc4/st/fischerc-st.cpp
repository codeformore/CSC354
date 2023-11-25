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
#include "err.hpp"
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
*** RETURN : @return err_t ***
********************************************************************/
err_t ST::Insert(st_entry entry)
{
    err_t error = IsValidSymbol(entry.symbol, &entry.symbol);
    if (!error.err_flag)
    {
        transform(entry.symbol.begin(), entry.symbol.end(), entry.symbol.begin(), [](unsigned char c){ return std::tolower(c); });
        st_entry data;
        if (bst.SearchNode(entry, &data))
            error = set_err(error, entry.symbol + " is already defined.");
        else
            bst.InsertNode(entry);
    }
    return error;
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
    st_entry key;
    transform(symbol.begin(), symbol.end(), symbol.begin(), [](unsigned char c){ return std::tolower(c); });
    key.symbol = symbol;
    return bst.SearchNode(key, entry);
}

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
err_t ST::IsValidSymbol(string symbolStr, string* symbol)
{
    err_t error;

    //Check if the symbol is too long
    if (symbolStr.length() > 27) 
        error = set_err(error, "Symbol exceeds 27 characters.");

    //Check if symbolStr is empty
    if (symbolStr.length() == 0)
        error = set_err(error, "No symbol found.");

    //Check if the first character is alphabetic
    if (!error.err_flag && !isalpha(symbolStr.at(0)))
        error = set_err(error, "Symbol does not start with alphabetic character.");

    //Check if the reset of the characters are valid characters
    for (int i = 1; !error.err_flag && i < symbolStr.length(); i++) 
    {
        char currentChar = symbolStr[i];
        if (!isalnum(currentChar) && currentChar != '_')
            error = set_err(error, "Invalid character in symbol (Valid Characters: a..z,A..Z,0..9,_).");
    }

    //If string is valid, then return the significant part of the symbol.
    if (!error.err_flag)
    {
        if (symbolStr.length() > 5) *symbol = symbolStr.substr(0,5);
        else *symbol = symbolStr;
    }

    return error;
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
    cout << "Symbol\t|RFlag\t|Value\t|EFlag" << endl;
    bst.Print(false);
}

/********************************************************************
*** FUNCTION Dump ***
*********************************************************************
*** DESCRIPTION : Dumps the ST to the given ofstream ***
*** INPUT ARGS : ofstream& outFile - The file to print to. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
void ST::Dump(ofstream& outFile)
{
    outFile << "Symbol\t|RFlag\t|Value\t|EFlag" << endl;
    bst.Dump(outFile);
}