/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : This contains the error handling framework. ***
*** EXPORTED FUNCTIONALITY : 

********************************************************************/
#include "err.hpp"

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overload of to_string for err_t struct ***
*** INPUT ARGS : err_t e ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string to_string(err_t e)
{
    string output = e.file_name;
    output += ":" + to_string(e.line_num) + ": ";
    output += e.msg + "\nInput: ";
    output += e.line;
    return output;
}

/********************************************************************
*** FUNCTION operator|= ***
*********************************************************************
*** DESCRIPTION : Overload of |= operator for err_t struct. ***
*** INPUT ARGS : in_args ***
*** OUTPUT ARGS : out_args ***
*** IN/OUT ARGS : in_out_args ***
*** RETURN : return_type ***
********************************************************************/
err_t& operator|=(err_t& a, err_t b)
{
    if (b.msg.length() != 0)
        a.msg += "\n" + b.msg;
    a.err_flag |= b.err_flag;
    a.crit_err |= b.crit_err;
    return a;
}