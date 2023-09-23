/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : File IO Functions for SYMBOLS.DAT file ***
*** EXPORTED FUNCTIONALITY : 
* ReadSymbolFile - Reads the symbols from symbols file.
********************************************************************/

#ifndef _STIO_H
#define _STIO_H

#include "fischerc-st.hpp"
#include <string>
using namespace std;

/********************************************************************
*** FUNCTION ReadSymbolFile ***
*********************************************************************
*** DESCRIPTION : Reads the symbols from symbols file. ***
*** INPUT ARGS : string SYMBOL_FILE - file path for symbols file ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ST* st - The symbol table to populate. ***
*** RETURN : bool - true if an error occurred ***
********************************************************************/
bool ReadSymbolFile(ST* st, string SYMBOL_FILE);

/********************************************************************
*** FUNCTION isValidSymbol ***
*********************************************************************
*** DESCRIPTION : Determines if the symbol parsed is valid or not,
    and truncates symbol to significant portion. ***
*** INPUT ARGS : @param symbolStr The symbol to parse.
                 @param line_num The current line number.
                 @param fileName The path to the current file. ***
*** OUTPUT ARGS : @param symbol The significant part of the symbol. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the symbol was valid or not. ***
********************************************************************/
bool isValidSymbol(string symbolStr, string* symbol, int line_num, string fileName);

/********************************************************************
*** FUNCTION isValidRFlag ***
*********************************************************************
*** DESCRIPTION : Determines if the rflag parsed is valid or not,
    and outputs the parsed value. ***
*** INPUT ARGS : @param rflagStr The rflag to parse.
                 @param line_num The current line number. 
                 @param fileName The path to the current file.***
*** OUTPUT ARGS : @param rflag The parsed rflag as a bool. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the rflag was valid or not. ***
********************************************************************/
bool isValidRFlag(string rflagStr, bool* rflag, int line_num, string fileName);

/********************************************************************
*** FUNCTION isValidValue ***
*********************************************************************
*** DESCRIPTION : Determines if the value parsed is valid or not,
    and outputs the parsed value. ***
*** INPUT ARGS : @param valueStr The value to parse.
                 @param line_num The current line number. 
                 @param fileName The path to the current file.***
*** OUTPUT ARGS : @param rflag The parsed value as a bool. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the value was valid or not. ***
********************************************************************/
bool isValidValue(string valueStr, int* value, int line_num, string fileName);

#endif