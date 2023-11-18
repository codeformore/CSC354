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
#include <iomanip>
#include <string>
using namespace std;

const string SYMBOLS_FILE_PATH = "tests/SYMBOLS.DAT";
const string EXPR_FILE_PATH = "tests/EXPR.DAT";

int main()
{

    //Create register symbol table
    ST rst;
    st_entry next_in;
    next_in.symbol = "A"; next_in.value = 0; rst.Insert(next_in); //A = 0
    next_in.symbol = "X"; next_in.value = 1; rst.Insert(next_in); //X = 1
    next_in.symbol = "L"; next_in.value = 2; rst.Insert(next_in); //L = 2
    next_in.symbol = "B"; next_in.value = 3; rst.Insert(next_in); //B = 3
    next_in.symbol = "S"; next_in.value = 4; rst.Insert(next_in); //S = 4
    next_in.symbol = "T"; next_in.value = 5; rst.Insert(next_in); //T = 5
    next_in.symbol = "F"; next_in.value = 6; rst.Insert(next_in); //F = 6
    next_in.symbol = "PC"; next_in.value = 8; rst.Insert(next_in); //PC = 8
    next_in.symbol = "SW"; next_in.value = 9; rst.Insert(next_in); //SW = 9

    //Test format 2 expressions
    cout << "PARSING FORMAT 2 EXPRESSIONS" << endl << endl;
    exp_eval out;
    err_t error = format2_parse("A,X", rst, &out);
    cout << hex << out.value << endl;
    error |= format2_parse("PC,T", rst, &out);
    cout << out.value << endl;
    error |= format2_parse("F,SW", rst, &out);
    cout << out.value << endl;
    if (error.err_flag)
        cout << to_string(error) << endl << dec;

    //Populate Symbol Table
    cout << "READING SYMBOLS FILE" << endl << endl;
    ST st;
    bool symbol_error = ReadSymbolFile(&st, SYMBOLS_FILE_PATH);
    if (symbol_error) cout << "Error Parsing " << SYMBOLS_FILE_PATH << ". See above for more information." << endl << endl;
    st_entry extrnEntry;
    extrnEntry.eFlag = true; extrnEntry.rflag = false; extrnEntry.symbol = "out"; extrnEntry.value = 0; st.Insert(extrnEntry);

    //Evaluate Expression
    cout << "READING EXPRESSIONS FILE" << endl << endl;
    LT lt;
    ReadExprFile(st, EXPR_FILE_PATH, &lt);
    if (symbol_error) cout << "Error Parsing " << EXPR_FILE_PATH << ". See above for more information." << endl << endl;

    //Print Literal Table
    cout << "PRINTING LITERAL TABLE" << endl << endl;
    lt.DisplayList();

}