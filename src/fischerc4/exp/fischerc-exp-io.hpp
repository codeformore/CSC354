/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains functions to handle file io with expression
handling. ***
*** EXPORTED FUNCTIONALITY : 
* ReadExprFile - Reads a file of expressions and evaluates them
        based on the given symbol table.
********************************************************************/
#ifndef _EXP_IO_H
#define _EXP_IO_H

#include "fischerc-exp-parse.hpp"

/********************************************************************
*** FUNCTION ReadExprFile ***
*********************************************************************
*** DESCRIPTION : Reads a file of expressions and evaluates them
based on the given symbol table. ***
*** INPUT ARGS : @param st The symbol table to use.
                 @param FILE_NAME The file name to use. ***
*** OUTPUT ARGS : @param lt The literal table constructed from 
                    expressions file. ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool ReadExprFile(ST& st, const string FILE_NAME, LT* lt);

/********************************************************************
*** FUNCTION trim_whitespace ***
*********************************************************************
*** DESCRIPTION : Removes whitespace characters on ends of string. ***
*** INPUT ARGS : @param s The string to trim. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string trim_whitespace(string s);

#endif