/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Pass 2 Functions ***
*** EXPORTED FUNCTIONALITY : 

********************************************************************/

#include "fischerc-pass2.hpp"

/********************************************************************
*** FUNCTION calculateAddress ***
*********************************************************************
*** DESCRIPTION : Calculates the address for the instruction ***
*** INPUT ARGS : exp_eval expEval - The expression eval data
                 int adrNextInstr - loc_ctr + format or the address of the next instruction
                 int base - The current base value ***
*** OUTPUT ARGS : int& adr - The address calculated
                  bool& baseUsed - True if base relative was used ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t calculateAddress(exp_eval expEval, int adrNextInstr, int base, int& adr, bool& baseUsed)
{
    err_t error;

    baseUsed = false;
    adr = expEval.value - adrNextInstr;
    if (adr < -2048 || adr > 2047)
    {
        if (base != -1)
        {
            adr = expEval.value - base;
            baseUsed = true;
            if (adr < 0 || adr > 4095)
                error = set_err(error, "Out of range of Base and PC. Consider using format 4 instruction.");
        }
        else
            error = set_err(error, "Out of range of PC. Consider using base register.");
    }

    return error;
}