/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Pass 2 Functions ***
*** EXPORTED FUNCTIONALITY : 

********************************************************************/

#ifndef _PASS2_H
#define _PASS2_H

#include "err.hpp"
#include "fischerc-lt.hpp"
#include "fischerc-st.hpp"
#include <fstream>
#include <string>

/********************************************************************
*** FUNCTION pass2 ***
*********************************************************************
*** DESCRIPTION : Pass 2 of the assembly process ***
*** INPUT ARGS : string file_name - The name of the file to process ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ifstream & inFile - The input file handle
                  ofstream & listingFile - The listing file handle
                  ofstream & objFile - The object file handle
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass2(ifstream& inFile, ofstream& listingFile, ofstream& objFile, ST& st, LT& lt, string file_name);

#endif