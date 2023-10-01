/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains function needed for parsing an expression. ***
*** EXPORTED FUNCTIONALITY : 

********************************************************************/

#include "fischerc-lt.hpp"
#include "fischerc-stio.hpp"
#include <cstdint>

struct exp_eval
{
    int value;
    bool rflag;
    bool index;
    bool immediate;
    bool indirect;
};

/********************************************************************
*** FUNCTION hexctouint8 ***
*********************************************************************
*** DESCRIPTION : Turns a char into the number the char represents in
base 16. ***
*** INPUT ARGS : @param c The char to convert ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : uint8_t ***
********************************************************************/
uint8_t hexctouint8(char c);

/********************************************************************
*** FUNCTION stringToAsciiBytes ***
*********************************************************************
*** DESCRIPTION : Turns a string into ascii code array of bytes. ***
*** INPUT ARGS : @param s The string to convert ***
*** OUTPUT ARGS : @param out The place to store the bytes ***
*** IN/OUT ARGS : NA ***
*** RETURN : void ***
********************************************************************/
void stringToAsciiBytes(string s, uint8_t* out);

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overload of to_string for exp_eval structs. ***
*** INPUT ARGS : @param ee the exp_eval to convert to string. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string to_string(exp_eval ee);

/********************************************************************
*** FUNCTION operator+ ***
*********************************************************************
*** DESCRIPTION : Adds an expression to another expression ***
*** INPUT ARGS : @param a left side
                 @param b right side ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : exp_eval ***
********************************************************************/
exp_eval operator+(const exp_eval &a, const exp_eval &b);

/********************************************************************
*** FUNCTION operator- ***
*********************************************************************
*** DESCRIPTION : Subtracts an expression from another expression. You should
only subtract expressions with the same immediate, index, and indirect flags
set. ***
*** INPUT ARGS : @param a left side
                 @param b right side ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : exp_eval ***
********************************************************************/
exp_eval operator-(const exp_eval &a, const exp_eval &b);

/********************************************************************
*** FUNCTION exp_parse ***
*********************************************************************
*** DESCRIPTION : Parses an expression and returns an exp_eval object
with the information on the parsed expression. ***
*** INPUT ARGS : @param exp_str The expression string.
                 @param st The symbol table to use in evaluation of expression ***
*** OUTPUT ARGS : @param evaluated_exp A exp_eval struct containing info of expression parse ***
*** IN/OUT ARGS : @param lt The literal table to add a literal expression to ***
*** RETURN : @return bool True for error has occurred in expression parsing. ***
********************************************************************/
bool exp_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt);

/********************************************************************
*** FUNCTION non_literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a non-literal expression ***
*** INPUT ARGS : @param exp_str The non-literal expression string.
                 @param st The symbol table to use in evaluation of expression ***
*** OUTPUT ARGS : @param evaluated_exp A exp_eval struct containing info of expression parse ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool non_literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp);

/********************************************************************
*** FUNCTION literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a literal expression ***
*** INPUT ARGS : @param exp_str The non-literal expression string.
                 @param st The symbol table to use in evaluation of expression ***
*** OUTPUT ARGS : @param evaluated_exp A exp_eval struct containing info of expression parse ***
*** IN/OUT ARGS : @param lt The literal table to add a literal expression to ***
*** RETURN : bool ***
********************************************************************/
bool literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt);

/********************************************************************
*** FUNCTION parse_subexpression ***
*********************************************************************
*** DESCRIPTION : Parses a subexpression determining if it is a symbol
or an absolute value. ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : @param sub_exp_eval The output of subexpression eval. ***
*** IN/OUT ARGS : @param index the current index ***
*** RETURN : bool ***
********************************************************************/
bool parse_subexpression(string exp_str, ST& st, exp_eval* evaluated_exp, int* index);