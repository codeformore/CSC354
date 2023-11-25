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
#include "fischerc-exp-parse.hpp"
#include "ot.hpp"
#include "fischerc-oft.hpp"
#include <fstream>
#include <string>
using namespace std;

struct line_parse_data_p2_t
{
    int line_num = 0;
    int loc_ctr = 0;
    string label = "";
    string operation = "";
    string expression = "";
    bool comment_line;
    bool has_label = false;
};


/********************************************************************
*** FUNCTION pass2 ***
*********************************************************************
*** DESCRIPTION : Pass 2 of the assembly process ***
*** INPUT ARGS : string file_name - The name of the file to process
                 int prog_length - The length of the program ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ifstream & inFile - The input file handle
                  ofstream & listingFile - The listing file handle
                  ofstream & objFileName - The object file name
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass2(ifstream& inFile, ofstream& listingFile, string objFileName, ST& st, LT& lt, string file_name, int prog_length);

/********************************************************************
*** FUNCTION resolve_assembly_directive_p2 ***
*********************************************************************
*** DESCRIPTION : Resolves an assembly directive in pass 2. ***
*** INPUT ARGS : line_parse_data_p2_t line_data - The line data
                 string prog_name - The name of the program ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : OFT& objFile - The object file handle
                  ofstream& listingFile - The listing file handle
                  ST& st - The symbol table
                  int& base - The value of the base register ***
*** RETURN : err_t ***
********************************************************************/
err_t resolve_assembly_directive_p2(line_parse_data_p2_t line_data, string prog_name, OFT& objFile, ofstream& listingFile, ST& st, int& base);

/********************************************************************
*** FUNCTION calculateAddress ***
*********************************************************************
*** DESCRIPTION : Calculates the address for the instruction ***
*** INPUT ARGS : exp_eval expEval - The expression eval data
                 int adrNextInstr - loc_ctr + format or the address of the next instruction
                 int base - The current base value
                 bool format4 - Is it a format 4 instruction ***
*** OUTPUT ARGS : int& adr - The address calculated
                  bool& baseUsed - True if base relative was used ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t calculateAddress(exp_eval expEval, int adrNextInstr, int base, bool format4,  int& adr, bool& baseUsed);

/********************************************************************
*** FUNCTION assembleInstruction ***
*********************************************************************
*** DESCRIPTION : Creates the object code for an instruction ***
*** INPUT ARGS : opcode_t operation - The opcode and format of instruction
                 AddressingMode adrMode - The address mode
                 bool indexing - If indexing is used
                 bool baseUsed - If base is used otherwise assume PC-relative
                 int adr - The address field of the instruction ***
*** OUTPUT ARGS : string& objCode - The object code created ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t assembleInstruction(opcode_t operation, AddressMode adrMode, bool indexing, bool baseUsed, int adr, string& objCode);

/********************************************************************
*** FUNCTION parse_line_p2 ***
*********************************************************************
*** DESCRIPTION : Parses the given line for pass 2 information ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : line_parse_data_p2_t* line_data ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t parse_line_p2(string line, line_parse_data_p2_t* line_data);

/********************************************************************
*** FUNCTION createListingLine ***
*********************************************************************
*** DESCRIPTION : Creates a listing line ***
*** INPUT ARGS : line_parse_data_p2 line_data - The line data
                 string objCode - The object code ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string createListingLine(line_parse_data_p2_t line_data, string objCode);

#endif