/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains various parsing functions ***
*** EXPORTED FUNCTIONALITY : 
* read_next_token - Will move through whitespace, then read the token.
********************************************************************/

#ifndef _PARSE_H
#define _PARSE_H

#include "err.hpp"
#include <string>

/********************************************************************
*** FUNCTION read_next_token ***
*********************************************************************
*** DESCRIPTION : Will move through whitespace, then read the token. ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : string& token - The token read
                  bool& token_read - Was the token found ***
*** IN/OUT ARGS : int& index - The current index in the line.
Returns the index after the last character in token read ***
*** RETURN : err_t ***
********************************************************************/
err_t read_next_token(string line, int& index, bool& token_read, string& token);

/********************************************************************
*** FUNCTION read_next_symbol ***
*********************************************************************
*** DESCRIPTION : Will move through any commas, then read the token. ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : string& token - The token read
                  bool& token_read - Was the token found ***
*** IN/OUT ARGS : int& index - The current index in the line.
Returns the index after the last character in token read ***
*** RETURN : void ***
********************************************************************/
void read_next_symbol(string line, int& index, bool& token_read, string& token);

#endif