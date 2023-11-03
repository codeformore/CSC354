/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A test program for the opcode table ***
********************************************************************/
#include "ot.hpp"
#include <iostream>

int main()
{
    opcode_t output = OT::Search("j");
    cout << "Format: " << output.format << " Opcode: " << to_string(output.opcode) << endl;

    output = OT::Search("Add");
    cout << "Format: " << output.format << " Opcode: " << to_string(output.opcode) << endl;

    output = OT::Search("lda");
    cout << "Format: " << output.format << " Opcode: " << to_string(output.opcode) << endl;

    output = OT::Search("lll");
    cout << "Format: " << output.format << " Opcode: " << to_string(output.opcode) << endl;
}
