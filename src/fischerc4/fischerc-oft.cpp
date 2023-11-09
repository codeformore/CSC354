/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains the code for the object file handler which
handles the creation of all records for the object file. ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#include "fischerc-oft.hpp"
#include "fischerc-parse.hpp"
#include <iomanip>

/********************************************************************
*** FUNCTION AppendTextRecord ***
*********************************************************************
*** DESCRIPTION : Adds the given object code to the text record ***
*** INPUT ARGS : string objCode - The object code to add
                 int start_adr - The starting address of the code ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void  ***
********************************************************************/
void OFT::AppendTextRecord(string objCode, int start_adr)
{
    if (textRecordStartAdr + textRecordLength != start_adr || textRecordLength + objCode.length() > 60) //Max Length of text record
    {
        objFile << "T^" << setfill('0') << setw(6) << hex << textRecordStartAdr << "^";
        objFile << setw(2) << textRecordLength << "^" << textRecordContent << endl;
        textRecordStartAdr = start_adr;
        textRecordLength = 0;
        textRecordContent = "";
    }
    textRecordLength += objCode.length();
    textRecordContent += objCode + "^";
}

/********************************************************************
*** FUNCTION CreateReferenceRecord ***
*********************************************************************
*** DESCRIPTION : Creates a reference record in the objFile ***
*** INPUT ARGS : string symbols - The comma-separated list of symbols
                 ST& st - The symbol table to add the symbols to ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t  ***
********************************************************************/
err_t CreateReferenceRecord(string symbols, ST& st)
{
    err_t error;
    string recordContent = "";
    string symbolOut;
    int numSymbols = 0;
    int index = 0;
    bool symbolRead;

    read_next_symbol(symbols, index, symbolRead, symbolOut);
    while (symbolRead)
    {
        st_entry new_symbol;
        new_symbol.eFlag = true;
        new_symbol.rflag = true;
        new_symbol.symbol = symbolOut;
        new_symbol.value = 0;
        error |= st.Insert(new_symbol);
        
        if (!error.err_flag)
        {
            if (symbolOut.length() > 6) 
                symbolOut = symbolOut.substr(0, 6);
            recordContent += symbolOut + "^";
            numSymbols++;
        }
        read_next_symbol(symbols, index, symbolRead, symbolOut);
    }

    return error;
}