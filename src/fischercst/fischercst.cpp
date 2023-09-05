/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : This program reads in a SYMBOLS.DAT text file and
inserts all symbols in the file to a symbol table. Then, we perform
lookups of these symbols by reading TEST.DAT file. ***
********************************************************************/

#include "st.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <string>
using namespace std;

const unsigned int MAX_CHARS_PER_LINE = 200;

bool isValidSymbol(string symbolStr, string* symbol, int line_num);
bool isValidRFlag(string rflagStr, bool* rflag, int line_num);
bool isValidValue(string valueStr, int* value, int line_num);

int main()
{

    //Create symbol table
    ST st;

    cout << "\n\tREADING SYMBOLS.DAT\n";

    //Read SYMBOLS.DAT
    ifstream symbolsFile;
    symbolsFile.open("SYMBOLS.DAT");
    if (!symbolsFile.is_open())
    {
        cout << "SYMBOLS.DAT was not found." << endl;
    }

    //While not EOF
    string line;
    unsigned int line_num = 0;
    while (getline(symbolsFile, line))
    {
        //Parse Line
        line_num++;
        istringstream iss;
        iss.str(line);
        string symbolStr, rflagStr, valueStr;
        iss >> symbolStr >> rflagStr >> valueStr;

        //Validate Syntax
        string symbol; bool rflag; int value;
        if (!isValidSymbol(symbolStr, &symbol, line_num)) continue;
        else if (!isValidRFlag(rflagStr, &rflag, line_num)) continue;
        else if (!isValidValue(valueStr, &value, line_num)) continue;

        //Insert into Symbol Table
        st_entry new_entry = { symbol, rflag, value };
        st.Insert(new_entry);

        //Print New Entry
        st.Lookup(new_entry.symbol, &new_entry);
        cout << "INSERTED: " << to_string(new_entry) << endl;
    }
    
    symbolsFile.close();

    cout << "\n\tREADING TEST.DAT\n";

    //Read TEST.DAT
    ifstream testFile;
    testFile.open("TEST.DAT");
    if (!testFile.is_open())
    {
        cout << "TEST.DAT was not found." << endl;
    }

    //While not EOF
    line_num = 0;
    while (getline(testFile, line))
    {
        //Parse Line
        line_num++;
        istringstream iss;
        iss.str(line);
        string symbolStr;
        iss >> symbolStr;

        //Validate Syntax
        string symbol;
        if (!isValidSymbol(symbolStr, &symbol, line_num)) continue;

        //Perform Lookup
        st_entry data = {symbol};
        if (st.Lookup(symbol, &data))
            cout << "Symbol Found: " << to_string(data) << endl;
        else
            cout << "Symbol Not Found: " << symbol << endl;
    }
    
    testFile.close();

    cout << "\n\tPERFORMING TRAVERSAL\n";

    //Perform Traversal
    st.Traverse();

}

/********************************************************************
*** FUNCTION isValidSymbol ***
*********************************************************************
*** DESCRIPTION : Determines if the symbol parsed is valid or not,
    and truncates symbol to significant portion. ***
*** INPUT ARGS : @param symbolStr The symbol to parse.
                 @param line_num The current line number. ***
*** OUTPUT ARGS : @param symbol The significant part of the symbol. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the symbol was valid or not. ***
********************************************************************/
bool isValidSymbol(string symbolStr, string* symbol, int line_num)
{
    bool valid = true;

    //Check if the symbol is too long
    if (symbolStr.length() > 27) 
    {
        cerr << "SYMBOLS.DAT:" << line_num << ": ERROR: Symbol exceeds 27 characters.\n";
        valid = false;
    }

    //Check if symbolStr is empty
    if (symbolStr.length() == 0)
    {
        cerr << "SYMBOLS.DAT:" << line_num << ": ERROR: No symbol found.\n";
        valid = false;
    }

    //Check if the first character is alphabetic
    if (valid && !isalpha(symbolStr.at(0)))
    {
        cerr << "SYMBOLS.DAT:" << line_num << ": ERROR: Symbol does not start with alphabetic character.\n";
        valid = false;
    }

    //Check if the reset of the characters are valid characters
    for (int i = 1; valid && i < symbolStr.length(); i++) 
    {
        char currentChar = symbolStr[i];
        if (!isalnum(currentChar) && currentChar != '_')
        {
            cerr << "SYMBOLS.DAT:" << line_num << ":" << i+1 << ": ERROR: Invalid character in symbol (Valid Characters: a..z,A..Z,0..9,_).\n";
            valid = false;
        }
    }

    //If string is valid, then return the significant part of the symbol.
    if (valid)
    {
        if (symbolStr.length() > 5) *symbol = symbolStr.substr(0,5);
        else *symbol = symbolStr;
    }

    return valid;
}

/********************************************************************
*** FUNCTION isValidRFlag ***
*********************************************************************
*** DESCRIPTION : Determines if the rflag parsed is valid or not,
    and outputs the parsed value. ***
*** INPUT ARGS : @param rflagStr The rflag to parse.
                 @param line_num The current line number. ***
*** OUTPUT ARGS : @param rflag The parsed rflag as a bool. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the rflag was valid or not. ***
********************************************************************/
bool isValidRFlag(string rflagStr, bool* rflag, int line_num)
{
    bool valid = true;
    //Make rflagStr lower case
    transform(rflagStr.begin(), rflagStr.end(), rflagStr.begin(), [](unsigned char c){ return std::tolower(c); });

    if (rflagStr == "0" || rflagStr == "t" || rflagStr == "true")
    {
        *rflag = true;
    }
    else if (rflagStr == "1" || rflagStr == "f" || rflagStr == "false")
    {
        *rflag = false;
    }
    else
    {
        cerr << "SYMBOLS.DAT:" << line_num << ": ERROR: Invalid rflag. Must be false (0,f,F,false,False,FALSE) or true (1,t,T,true,True,TRUE)\n";
        valid = false;
    }

    return valid;
}

/********************************************************************
*** FUNCTION isValidValue ***
*********************************************************************
*** DESCRIPTION : Determines if the value parsed is valid or not,
    and outputs the parsed value. ***
*** INPUT ARGS : @param valueStr The value to parse.
                 @param line_num The current line number. ***
*** OUTPUT ARGS : @param rflag The parsed value as a bool. ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return A bool that says if the value was valid or not. ***
********************************************************************/
bool isValidValue(string valueStr, int* value, int line_num)
{
    bool valid = true;

    try
    {
        *value = stoi(valueStr);
    }
    catch(const invalid_argument& e)
    {
        cerr << "SYMBOLS.DAT:" << line_num << ": ERROR: Invalid value. Must be a signed integer.\n";
        valid = false;
    }
    
    return valid;
}