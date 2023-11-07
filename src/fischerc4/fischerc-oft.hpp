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
    int textRecordLength;
    string textRecordContent;
    int textRecordStartAdr;
    MRT mrt;

public:
    err_t AppendTextRecord(uint8_t objCode[], int start_adr);
    err_t CreateReferenceRecord(string symbols);
    err_t CreateDefineRecord(string symbols, ST& st);
    err_t CreateHeaderRecord(string name, int start_adr, int prog_length);
    err_t CreateModificationRecord(int loc_ctr, st_entry symbol, bool format4, bool add);
};

#endif