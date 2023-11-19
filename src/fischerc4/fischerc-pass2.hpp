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
                  ofstream & objFileName - The object file name
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass2(ifstream& inFile, ofstream& listingFile, string objFileName, ST& st, LT& lt, string file_name);

/********************************************************************
*** FUNCTION calculateAddress ***
*********************************************************************
*** DESCRIPTION : Calculates the address for the instruction ***
*** INPUT ARGS : exp_eval expEval - The expression eval data
                 int adrNextInstr - loc_ctr + format or the address of the next instruction
                 int base - The current base value ***
*** OUTPUT ARGS : int& adr - The address calculated
                  bool& baseUsed - True if base relative was used ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t calculateAddress(exp_eval expEval, int adrNextInstr, int base, int& adr, bool& baseUsed);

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

#endif