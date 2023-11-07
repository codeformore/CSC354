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
#ifndef _OT_H
#define _OT_H

#include <string>
using namespace std;

struct opcode_t
{
    uint8_t opcode;
    int format = 0;
};

const int NUM_OF_INSTRUCTIONS = 59;

class OT
{
private:
    static string mnemonic[NUM_OF_INSTRUCTIONS];
    static uint8_t opcode[NUM_OF_INSTRUCTIONS];
    static int format[NUM_OF_INSTRUCTIONS];
public:
    /********************************************************************
    *** FUNCTION Search ***
    *********************************************************************
    *** DESCRIPTION : Searches the opcode table for the given operation string ***
    *** INPUT ARGS : string operation - The string to search with ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : opcode_t ***
    ********************************************************************/
    static opcode_t Search(string operation);
};

#endif