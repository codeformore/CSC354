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
#ifndef _EXP_PARSE_H
#define _EXP_PARSE_H

#include "fischerc-lt.hpp"
#include "fischerc-stio.hpp"
#include <cstdint>

enum AddressMode {
    error=0,
    immediate,
    indirect,
    simple
};

struct exp_eval
{
    int value;
    bool rflag;
    bool index;
    AddressMode adrMode;
    bool extrn;
};

struct extrn_exp
{
    bool extrn1 = false;
    st_entry extrnSymbol1;
    bool extrn2 = false;
    st_entry extrnSymbol2;
    bool extrn2Add;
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
*** DESCRIPTION : Turns a string into ascii code string. ***
*** INPUT ARGS : @param s The string to convert ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string stringToAsciiBytes(string s);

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
*** FUNCTION parse_integer_operand ***
*********************************************************************
*** DESCRIPTION : Converts an integer operand into an integer ***
*** INPUT ARGS : string expression - The expression to parse ***
*** OUTPUT ARGS : int& output - The output integer ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool parse_integer_operand(string expression, int& output);

/********************************************************************
*** FUNCTION combineExpressions ***
*********************************************************************
*** DESCRIPTION : Adds an expression to another expression. You should
only add expressions with the same immediate, index, and indirect flags
set. ***
*** INPUT ARGS : @param a expression to add
                 @param add true for add false for subtract ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : @param b expression to add to ***
*** RETURN : bool ***
********************************************************************/
err_t combineExpressions(const exp_eval &a, exp_eval* b, bool add);

/********************************************************************
*** FUNCTION exp_parse ***
*********************************************************************
*** DESCRIPTION : Parses an expression and returns an exp_eval object
with the information on the parsed expression. ***
*** INPUT ARGS : @param exp_str The expression string.
                 @param st The symbol table to use in evaluation of expression ***
*** OUTPUT ARGS : @param evaluated_exp A exp_eval struct containing info of expression parse ***
*** IN/OUT ARGS : @param lt The literal table to add a literal expression to
                  @param extrn_symbol The external symbol if found ***
*** RETURN : @return err_t Error object ***
********************************************************************/
err_t exp_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt, extrn_exp* extrn_symbol);

/********************************************************************
*** FUNCTION non_literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a non-literal expression ***
*** INPUT ARGS : @param exp_str The non-literal expression string.
                 @param st The symbol table to use in evaluation of expression ***
*** OUTPUT ARGS : @param evaluated_exp A exp_eval struct containing info of expression parse
                  @param extrn_symbols The external symbols that were parsed ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
err_t non_literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp, extrn_exp* extrn_symbols);

/********************************************************************
*** FUNCTION literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a literal expression ***
*** INPUT ARGS : @param exp_str The non-literal expression string.
                 @param loc_ctr The current location counter. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : @param lt The literal table to add a literal expression to ***
*** RETURN : err_t ***
********************************************************************/
err_t literal_parse(string exp_str, LT* lt);

/********************************************************************
*** FUNCTION literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a literal expression. ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : @param value The value of the literal. ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t literal_operand_parse(string exp_str, string& value);

/********************************************************************
*** FUNCTION parse_subexpression ***
*********************************************************************
*** DESCRIPTION : Parses a subexpression determining if it is a symbol
or an absolute value. ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : @param sub_exp_eval The output of subexpression eval. ***
*** IN/OUT ARGS : @param index the current index
                  @param extrn_symbols The external symbols that were parsed ***
*** RETURN : err_t ***
********************************************************************/
err_t parse_subexpression(string exp_str, ST& st, exp_eval* evaluated_exp, int* index, extrn_exp* extrn_symbols);

/********************************************************************
*** FUNCTION format2_parse ***
*********************************************************************
*** DESCRIPTION : Parses a format 2 operand ***
*** INPUT ARGS : string exp_str - The expression to parse
                 ST& rst - The register symbol table ***
*** OUTPUT ARGS : exp_eval* evaluated_exp - The evaluated expression data ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t format2_parse(string exp_str, ST& rst, exp_eval* evaluated_exp);

#endif