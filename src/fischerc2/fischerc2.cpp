/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Tests the expression handling ***
********************************************************************/

#include "fischerc-stio.hpp"
#include <iostream>
#include <string>
using namespace std;

const string SYMBOLS_FILE_PATH = "SYMBOLS.DAT";

int main()
{

    //Populate Symbol Table
    ST st;
    bool symbol_error = ReadSymbolFile(&st, SYMBOLS_FILE_PATH);
    if (symbol_error) cout << "Error Parsing " << SYMBOLS_FILE_PATH << endl;

    //Evaluate Expression

    //Print Literal Table

}