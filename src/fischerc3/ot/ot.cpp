/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : The opcode table ***
*** EXPORTED FUNCTIONALITY : 
* Search - Searches the opcode table for the given operation string
********************************************************************/
#include "ot.hpp"
#include <algorithm>

#include <iostream>

string OT::mnemonic[NUM_OF_INSTRUCTIONS] = {"ADD","ADDF","ADDR","AND","CLEAR","COMP","COMPF",
                                            "COMPR","DIV","DIVF","DIVR","FIX","FLOAT","HIO","J",
                                            "JEQ","JGT","JLT","JSUB","LDA","LDB","LDCH","LDF","LDL",
                                            "LDS","LDT","LDX","LPS","MUL","MULF","MULR","NORM","OR",
                                            "RD","RMO","RSUB","SHIFTL","SHIFTR","SIO","SSK","STA",
                                            "STB","STCH","STF","STI","STL","STS","STSW","STT","STX",
                                            "SUB","SUBF","SUBR","SVC","TD","TIO","TIX","TIXR","WD"};

uint8_t OT::opcode[NUM_OF_INSTRUCTIONS] = {0x18,0x58,0x90,0x40,0xB4,0x28,0x88,0xA0,0x24,0x64,
                                           0x9C,0xC4,0xC0,0xF4,0x3C,0x30,0x34,0x38,0x48,0x00,
                                           0x68,0x50,0x70,0x08,0x6C,0x74,0x04,0xD0,0x20,0x60,
                                           0x98,0xC8,0x44,0xD8,0xAC,0x4C,0xA4,0xA8,0xF0,0xEC,
                                           0x0C,0x78,0x54,0x80,0xD4,0x14,0x7C,0xE8,0x84,0x10,
                                           0x1C,0x5C,0x94,0xB0,0xE0,0xF8,0x2C,0xB8,0xDC};

int OT::format[NUM_OF_INSTRUCTIONS] = {3,3,2,3,2,3,3,2,3,3,2,1,1,1,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
                                       3,3,3,3,3,3,2,3,2,2,1,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,1,
                                       3,2,3};

/********************************************************************
*** FUNCTION Search ***
*********************************************************************
*** DESCRIPTION : Searches the opcode table for the given operation string ***
*** INPUT ARGS : string operation - The string to search with ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : opcode_t ***
********************************************************************/
opcode_t OT::Search(string operation)
{
    opcode_t ret_val;
    int upper = NUM_OF_INSTRUCTIONS - 1;
    int lower = 0;
    //Uppercase string to match table 
    transform(operation.begin(), operation.end(), operation.begin(), [](unsigned char c){ return std::toupper(c); });

    bool found = false;
    while (!found && lower < upper)
    {
        int index = (upper+lower)/2;
        if (mnemonic[index] < operation)
            lower = index + 1;
        else if (mnemonic[index] > operation)
            upper = index - 1;
        else
        {
            found = true;
            ret_val.opcode = opcode[index];
            ret_val.format = format[index];
        }
    }

    return ret_val;
}