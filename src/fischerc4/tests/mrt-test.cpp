/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A test file for the Modification Record Table ***
********************************************************************/

#include "fischerc-mrt.hpp"

int main()
{

    MRT mrt;

    mrt.AddRecord(0x24, 5, true, "listb");
    mrt.AddRecord(0x54, 6, true, "listc");
    mrt.AddRecord(0x57, 6, true, "endc");
    mrt.AddRecord(0x57, 6, false, "listc");
    mrt.AddRecord(0x5A, 6, true, "endc");
    mrt.AddRecord(0x5A, 6, false, "listc");
    mrt.AddRecord(0x5A, 6, true, "proga");
    mrt.AddRecord(0x5D, 6, false, "endb");
    mrt.AddRecord(0x5D, 6, true, "listb");
    mrt.AddRecord(0x60, 6, true, "listb");
    mrt.AddRecord(0x60, 6, false, "proga");

    mrt.PrintRecords();

}