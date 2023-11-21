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
#ifndef _OFT_H
#define _OFT_H

#include <fstream>
#include <string>
#include "err.hpp"
#include "fischerc-st.hpp"
#include "fischerc-mrt.hpp"
using namespace std;

class OFT
{
private:
    ofstream objFile;
    int textRecordLength = 0;
    int numInstructs = 0;
    string textRecordContent = "";
    int textRecordStartAdr = 0;
    MRT mrt;

public:
    /********************************************************************
    *** FUNCTION OFT ***
    *********************************************************************
    *** DESCRIPTION : Constructor for the OFT ***
    *** INPUT ARGS : string objFileName - The name of the object file output ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : OFT ***
    ********************************************************************/
    OFT(string objFileName);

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
    void AppendTextRecord(string objCode, int start_adr);

    /********************************************************************
    *** FUNCTION CreateReferenceRecord ***
    *********************************************************************
    *** DESCRIPTION : Creates a reference record in the objFile ***
    *** INPUT ARGS : string symbols - The comma-separated list of symbols ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : err_t  ***
    ********************************************************************/
    err_t CreateReferenceRecord(string symbols, ST& st);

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
    err_t CreateDefineRecord(string symbols, ST& st);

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
    void CreateHeaderRecord(string name, int start_adr, int prog_length);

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
    *** RETURN : err_t  ***
    ********************************************************************/
    void CreateModificationRecord(int loc_ctr, string symbol, bool format4, bool add);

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
    void Finalize(int prog_start_adr);
};

#endif