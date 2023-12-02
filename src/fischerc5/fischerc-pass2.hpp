/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains pass 2 functions of the linker/loader ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#include "fischerc-st.hpp"
#include <fstream>
#include <string>
using namespace std;

/********************************************************************
*** FUNCTION pass2 ***
*********************************************************************
*** DESCRIPTION : Performs pass 2 of the linker/loader on 1 file ***
*** INPUT ARGS : int progAddr - The address of the program in mem
                 int csaddr - The address of the current control section ***
*** OUTPUT ARGS : ST& estab - The external symbol table generated ***
*** IN/OUT ARGS : ifstream& inFile - The input file handle
                  string& mem - The memory ***
*** RETURN : int - starting address ***
********************************************************************/
int pass2(int progAddr, int csaddr, ST& estab, ifstream& inFile, string& mem);