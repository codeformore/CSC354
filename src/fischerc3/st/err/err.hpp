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
#include <string>
using namespace std;

struct err_t
{
    string file_name = "";
    int line_num = 0;
    string msg = "";
    string line = "";
    bool err_flag = false;
    bool crit_err = false;
};

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overload of to_string for err_t struct ***
*** INPUT ARGS : err_t e ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string to_string(err_t e);

/********************************************************************
*** FUNCTION operator|= ***
*********************************************************************
*** DESCRIPTION : Overload of |= operator for err_t struct. ***
*** INPUT ARGS : in_args ***
*** OUTPUT ARGS : out_args ***
*** IN/OUT ARGS : in_out_args ***
*** RETURN : return_type ***
********************************************************************/
err_t& operator|=(err_t& a, err_t b);