/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/4/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : This program does something ***
********************************************************************/

#include "fischerc-st.hpp"
#include "fischerc-stio.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const string SYMBOL_FILE = "SYMBOLS.DAT";
const string TEST_FILE = "TEST.DAT";

int main()
{

    //Create symbol table
    ST st;

    cout << "\n\tREADING SYMBOLS.DAT\n";

    ReadSymbolFile(&st, SYMBOL_FILE);

    cout << "\n\tREADING TEST.DAT\n";

    //Read TEST.DAT
    ifstream testFile;
    testFile.open(TEST_FILE);
    if (!testFile.is_open())
    {
        cout << TEST_FILE << " was not found." << endl;
    }

    //While not EOF
    string line;
    int line_num = 0;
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
        if (!isValidSymbol(symbolStr, &symbol, line_num, TEST_FILE)) continue;

        //Perform Lookup
        st_entry data;
        data.symbol = symbol;
        if (st.Lookup(symbol, &data))
            cout << "Symbol Found: " << to_string(data) << endl;
        else
            cout << "Symbol Not Found: " << symbol << endl;
    }
    
    testFile.close();

    cout << "\n\tPERFORMING TRAVERSAL\n";

    st.Traverse();

}