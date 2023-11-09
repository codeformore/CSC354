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
*** INPUT ARGS : string symbols - The comma-separated list of symbols ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t  ***
********************************************************************/
err_t CreateReferenceRecord(string symbols)
{
    
}