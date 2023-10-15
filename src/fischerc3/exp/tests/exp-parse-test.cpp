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
#include "../fischerc-exp-io.hpp"
#include <iostream>
#include <string>
using namespace std;

const string SYMBOLS_FILE_PATH = "tests/SYMBOLS.DAT";
const string EXPR_FILE_PATH = "tests/EXPR.DAT";

int main()
{

    //Populate Symbol Table
    cout << "READING SYMBOLS FILE" << endl << endl;
    ST st;
    bool symbol_error = ReadSymbolFile(&st, SYMBOLS_FILE_PATH);
    if (symbol_error) cout << "Error Parsing " << SYMBOLS_FILE_PATH << ". See above for more information." << endl << endl;

    //Evaluate Expression
    cout << "READING EXPRESSIONS FILE" << endl << endl;
    LT lt;
    ReadExprFile(st, EXPR_FILE_PATH, &lt);
    if (symbol_error) cout << "Error Parsing " << EXPR_FILE_PATH << ". See above for more information." << endl << endl;

    //Print Literal Table
    cout << "PRINTING LITERAL TABLE" << endl << endl;
    lt.DisplayList();

}