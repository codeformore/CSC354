/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains functions to handle file io with expression
handling. ***
*** EXPORTED FUNCTIONALITY : 
* ReadExprFile - Reads a file of expressions and evaluates them
        based on the given symbol table.
********************************************************************/

#include "fischerc-exp-io.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <cctype>
using namespace std;

/********************************************************************
*** FUNCTION ReadExprFile ***
*********************************************************************
*** DESCRIPTION : Reads a file of expressions and evaluates them
based on the given symbol table. ***
*** INPUT ARGS : @param st The symbol table to use.
                 @param FILE_NAME The file name to use. ***
*** OUTPUT ARGS : @param lt The literal table constructed from 
                    expressions file. ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool ReadExprFile(ST& st, const string FILE_NAME, LT* lt)
{
    //Error Flag
    bool err_flag = false;

    //Read FILE_NAME
    ifstream exprFile;
    exprFile.open(FILE_NAME);
    if (!exprFile.is_open())
    {
        err_flag = true;
        cout << FILE_NAME << " was not found." << endl;
    }

    //Read until end of file
    string line;
    unsigned int line_num = 0;
    cout << "INPUT EXP\tVALUE\tRELOCATABLE\tINDEX\tINDIRECT\tIMMEDIATE" << endl;
    while (getline(exprFile, line))
    {
        line_num++;

        //Trim Whitespace
        line = trim_whitespace(line);

        //Parse and evaluate expression
        exp_eval output;
        extrn_exp extrn_symbol;
        err_t error = exp_parse(line, st, &output, lt, &extrn_symbol);
        err_flag |= error.err_flag;

        if (error.err_flag)
            cerr << to_string(error) << endl;
        else
        {
            if (line.length() > 16) line.resize(16);
            cout << left << setw(16) << line;
            cout << to_string(output);
            if (extrn_symbol.extrn1)
                cout << "   EXTRN";
            cout << endl;
        }
    }

    exprFile.close();

    return err_flag;
}

/********************************************************************
*** FUNCTION trim_whitespace ***
*********************************************************************
*** DESCRIPTION : Removes whitespace characters on ends of string. ***
*** INPUT ARGS : @param s The string to trim. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string trim_whitespace(string s)
{
    int begin = 0;
    int end = s.length();
    while (begin < end && isspace(s[begin])) begin++;
    while (begin < end && isspace(s[end])) end--;
    return s.substr(begin, end-begin+1);
}