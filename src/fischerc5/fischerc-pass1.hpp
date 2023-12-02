/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains the functions for pass 1. ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#ifndef _PASS_1_H
#define _PASS_1_H

#include "fischerc-st.hpp"
#include <fstream>
#include <string>

/********************************************************************
*** FUNCTION pass1 ***
*********************************************************************
*** DESCRIPTION : Performs pass 1 of the linker/loader on 1 file ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : ST& estab - The external symbol table generated ***
*** IN/OUT ARGS : ifstream& inFile - The input file handle
                  int& csaddr - The address of the current control section ***
*** RETURN : void ***
********************************************************************/
void pass1(int& csaddr, ST& estab, ifstream& inFile);

/********************************************************************
*** FUNCTION parseDefineRecord ***
*********************************************************************
*** DESCRIPTION : Parses a define record. ***
*** INPUT ARGS : string line - The record to parse
                 int csaddr - the current control section address ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ST& estab - The external symbol table
                  int& index - The current location in the line ***
*** RETURN : st_entry ***
********************************************************************/
st_entry parseDefineRecord(string line, int csaddr, int& index);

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