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
#include "fischerc-exp-parse.hpp"
#include <iostream>
#include <string>
using namespace std;

const string SYMBOLS_FILE_PATH = "SYMBOLS.DAT";

int main()
{

    //Populate Symbol Table
    ST st;
    bool symbol_error = ReadSymbolFile(&st, SYMBOLS_FILE_PATH);
    if (symbol_error) cout << "Error Parsing " << SYMBOLS_FILE_PATH << ". See above for more information." << endl;

    //Evaluate Expression
    LT dummy;
    string exp = "a111+5"; //Expected value: 25
    exp_eval output;
    exp_parse(exp, st, &output, &dummy);
    cout << to_string(output) << endl;

    //Print Literal Table

}