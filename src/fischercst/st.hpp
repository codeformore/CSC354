/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 1 ***
*** DUE DATE : 9/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Declares a symbol table ***
*** EXPORTED FUNCTIONALITY : 
********************************************************************/

#ifndef ST_HPP
#define ST_HPP
#include "bst.hpp"

const unsigned int NUM_OF_CHAR_IN_SYMBOL = 5;

//Define Symbol Table Entry Struct
struct st_entry
{
    char symbol[NUM_OF_CHAR_IN_SYMBOL];
    int value;
    bool mFlag = false;
};




#endif