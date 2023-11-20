/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Pass 1 Functions ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#ifndef _PASS1_H
#define _PASS1_H

#include "err.hpp"
#include "fischerc-lt.hpp"
#include "fischerc-st.hpp"
#include <fstream>
#include <string>

struct line_parse_data_p1_t
{
    string label = "";
    string operation = "";
    string expression = "";
    bool comment_line;
    bool has_label = false;
};

/********************************************************************
*** FUNCTION pass1 ***
*********************************************************************
*** DESCRIPTION : Pass 1 of the assembly process ***
*** INPUT ARGS : string file_name - The name of the file to process ***
*** OUTPUT ARGS : int& prog_length - The length of the program ***
*** IN/OUT ARGS : ifstream inFile - The input file handle
                  ofstream outFile - The output file handle
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass1(ifstream& inFile, ofstream& outFile, ST& st, LT& lt, string file_name, int& prog_length);

/********************************************************************
*** FUNCTION resolve_assembly_directive_p1 ***
*********************************************************************
*** DESCRIPTION : Resolves an assembly directive in pass 1 ***
*** INPUT ARGS : string operation - the possible assembly directive
                 string expression - the expression associated with the operation ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : int& loc_ctr - The location counter variable
                  ST* st - The symbol table ***
*** RETURN : err_t ***
********************************************************************/
err_t resolve_assembly_directive_p1(string operation, string expression, int& loc_ctr, ST* st);

/********************************************************************
*** FUNCTION parse_line_p1 ***
*********************************************************************
*** DESCRIPTION : Parses the given line for pass 1 information ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : line_parse_data_p1_t* line_data ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t parse_line_p1(string line, line_parse_data_p1_t* line_data);

#endif