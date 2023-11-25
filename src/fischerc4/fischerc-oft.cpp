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
#include <sstream>
#include <iostream> //DEBUG

/********************************************************************
*** FUNCTION OFT ***
*********************************************************************
*** DESCRIPTION : Constructor for the OFT ***
*** INPUT ARGS : string objFileName - The name of the object file output ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : OFT ***
********************************************************************/
OFT::OFT(string objFileName)
{
    objFile.open(objFileName);
}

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
    if (textRecordStartAdr + textRecordLength != start_adr || numInstructs == 10) //Max Length of text record
    {
        objFile << "T^" << right << setfill('0') << setw(6) << hex << textRecordStartAdr << "^";
        objFile << setw(2) << textRecordLength << "^" << textRecordContent << endl;
        textRecordStartAdr = start_adr;
        textRecordLength = 0;
        textRecordContent = "";
    }
    textRecordLength += objCode.length() / 2;
    numInstructs++;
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
err_t OFT::CreateReferenceRecord(string symbols, ST& st)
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
        //Add symbol to st
        st_entry new_symbol;
        new_symbol.eFlag = true;
        new_symbol.rflag = true;
        new_symbol.symbol = symbolOut;
        new_symbol.value = 0;
        error |= st.Insert(new_symbol);
        
        //If successfully added, then add symbol to R record
        if (!error.err_flag)
        {
            if (symbolOut.length() > 6) 
                symbolOut = symbolOut.substr(0, 6);
            stringstream new_content;
            new_content << setfill(' ') << setw(6) << left << symbolOut;
            recordContent += new_content.str() + "^";
            numSymbols++;
        }
        read_next_symbol(symbols, index, symbolRead, symbolOut);
    }

    //Print the R record if a symbol was added
    if (numSymbols != 0)
        objFile << "R^" << recordContent << endl;
    else
        error |= set_err(error, "There are no symbols in the extref.");

    return error;
}

/********************************************************************
*** FUNCTION CreateDefineRecord ***
*********************************************************************
*** DESCRIPTION : Adds a define record to the objFile ***
*** INPUT ARGS : string symbols - The comma-separated list of symbols
                    ST& st - the symbol table to reference ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t  ***
********************************************************************/
err_t OFT::CreateDefineRecord(string symbols, ST& st)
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
        //Lookup parsed symbol
        st_entry out_symbol;
        if (symbolOut.length() >= 6) symbolOut = symbolOut.substr(0, 5);
        bool found = st.Lookup(symbolOut, &out_symbol);
        
        //If found, add the content to record. Otherwise, set undefined error
        if (found)
        {
            stringstream new_content;
            new_content << setfill(' ') << setw(6) << left << out_symbol.symbol << "^";
            new_content << setfill('0') << setw(6) << right << out_symbol.value << "^";
            recordContent += new_content.str();
            numSymbols++;
        }
        else
            error |= set_err(error, symbolOut + "is undefined.");
        read_next_symbol(symbols, index, symbolRead, symbolOut);
    }

    //Print the D record if a symbol was added
    if (numSymbols != 0)
        objFile << "D^" << recordContent << endl;
    else
        error |= set_err(error, "There are no symbols in the extdef.");

    return error;
}

/********************************************************************
*** FUNCTION CreateHeaderRecord ***
*********************************************************************
*** DESCRIPTION : Adds a header record to the objFile ***
*** INPUT ARGS : string name - the name of the program
                    int start_adr - the starting address of the program
                    int prog_length - the program length ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void  ***
********************************************************************/
void OFT::CreateHeaderRecord(string name, int start_adr, int prog_length)
{
    if (name.length() > 5) name = name.substr(0,5);
    objFile << "H^" << setfill(' ') << setw(6) << left << name << "^";
    objFile << right  << hex << setfill('0') << setw(6) << start_adr << "^";
    objFile << setw(6) << prog_length << endl;
}

/********************************************************************
*** FUNCTION CreateModificationRecord ***
*********************************************************************
*** DESCRIPTION : Adds a modification record to the MRT ***
*** INPUT ARGS : int loc_ctr - the current value of the location counter
                    string symbol - the symbol to use in the modification record
                    bool format4 - is the modification record for a format4 instruction
                    bool add - is the modification an addition (true) or subtraction (false) ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void  ***
********************************************************************/
void OFT::CreateModificationRecord(int loc_ctr, string symbol, bool format4, bool add)
{
    if (format4)
        mrt.AddRecord(loc_ctr + 1, 5, add, symbol);
    else
        mrt.AddRecord(loc_ctr, 6, add, symbol);
}

/********************************************************************
*** FUNCTION Finalize ***
*********************************************************************
*** DESCRIPTION : Writes the current text record, dumps the modification records
and writes the end record ***
*** INPUT ARGS : int prog_start_adr - -1 for no start address otherwise the starting location ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void  ***
********************************************************************/
void OFT::Finalize(int prog_start_adr)
{
    //Write current text record
    objFile << "T^" << right << setfill('0') << setw(6) << hex << textRecordStartAdr << "^";
    objFile << setw(2) << textRecordLength << "^" << textRecordContent << endl;

    //Dumpy modification records
    mrt.DumpRecords(objFile);

    //Write end record
    objFile << "E";
    if (prog_start_adr != -1)
        objFile << "^" << setfill('0') << setw(6) << prog_start_adr;
    objFile.close();
}