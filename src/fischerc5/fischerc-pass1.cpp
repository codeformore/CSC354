/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains the functions for pass 1. ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#include "fischerc-pass1.hpp"
#include <iostream>

/********************************************************************
*** FUNCTION pass1 ***
*********************************************************************
*** DESCRIPTION : Performs pass 1 of the linker/loader on 1 file ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : ST& estab - The external symbol table generated ***
*** IN/OUT ARGS : ifstream& inFile - The input file handle
                  int& csaddr - The address of the current control section ***
*** RETURN : void ***
********************************************************************/
void pass1(int& csaddr, ST& estab, ifstream& inFile)
{
    string line;

    while (getline(inFile, line))
    {
        //If it is a define record
        if (line[0] == 'D' || line[0] == 'd')
        {
            int index = 1;
            while (index < line.length() - 1)
            {
                st_entry new_symbol = parseDefineRecord(line, csaddr, index);
                st_entry out_symbol;
                if (estab.Lookup(new_symbol.symbol, &out_symbol))
                    cerr << "Duplicate Symbol Error: " + new_symbol.symbol << endl;
                else
                    estab.Insert(new_symbol);
            }
        }
    }
}

/********************************************************************
*** FUNCTION parseDefineRecord ***
*********************************************************************
*** DESCRIPTION : Parses a define record. ***
*** INPUT ARGS : string line - The record to parse
                 int csaddr - the current control section address ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ST& estab - The external symbol table
                  int& index - The current location in the line ***
*** RETURN : st_entry ***
********************************************************************/
st_entry parseDefineRecord(string line, int csaddr, int& index)
{
    //Get symbol name
    st_entry new_symbol;
    new_symbol.symbol = trim_whitespace(line.substr(index, 5));
    index += 6;
    //Get value
    new_symbol.value = csaddr + stoi(line.substr(index, 6), 0, 16);
    index += 6;
    return new_symbol;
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
    int end = s.length() - 1;
    while (begin < end && isspace(s[begin])) begin++;
    while (begin < end && isspace(s[end])) end--;
    return s.substr(begin, end-begin+1);
}