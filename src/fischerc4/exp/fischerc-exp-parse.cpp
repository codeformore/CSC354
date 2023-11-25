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

#include "fischerc-exp-parse.hpp"
#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <iomanip>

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
uint8_t hexctouint8(char c)
{
    uint8_t ret_val;
    c = tolower(c);
    if (c >= '0' && c <= '9')
        ret_val = uint8_t(c - '0');
    else if (c >= 'a' && c <= 'f')
        ret_val = uint8_t(c - 'a') + 10;
    else
        throw invalid_argument("Invalid character to convert");
    
    return ret_val;
}

/********************************************************************
*** FUNCTION stringToAsciiBytes ***
*********************************************************************
*** DESCRIPTION : Turns a string into ascii code string. ***
*** INPUT ARGS : @param s The string to convert ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string stringToAsciiBytes(string s)
{
    stringstream out;
    out << hex << setfill('0');
    int ret_val = 0;
    for (int i = 0; i < s.length(); i++)
        out << setw(2) << static_cast<int>(s[i]);
    return out.str();
}

/********************************************************************
*** FUNCTION to_string ***
*********************************************************************
*** DESCRIPTION : Overload of to_string for exp_eval structs. ***
*** INPUT ARGS : @param ee the exp_eval to convert to string. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string to_string(exp_eval ee)
{
    string ret_val = "";
    ret_val += to_string(ee.value);
    ret_val += "\t";
    ret_val += to_string(ee.rflag);
    ret_val += "\t\t";
    ret_val += to_string(ee.index);
    ret_val += "\t";
    ret_val += to_string(ee.adrMode / 2);
    ret_val += "\t\t";
    ret_val += to_string(ee.adrMode % 2);
    return ret_val;
}

/********************************************************************
*** FUNCTION parse_integer_operand ***
*********************************************************************
*** DESCRIPTION : Converts an integer operand into an integer ***
*** INPUT ARGS : string expression - The expression to parse ***
*** OUTPUT ARGS : int& output - The output integer ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool parse_integer_operand(string expression, int& output)
{
    bool error = false;
    if (expression[0] == '#')
        expression = expression.substr(1);
    try
    {
        output = stoi(expression);
    }
    catch(invalid_argument const& e)
    {
        error = true;
    }
    return error;
}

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
*** RETURN : err_t ***
********************************************************************/
err_t combineExpressions(const exp_eval &a, exp_eval* b, bool add)
{
    err_t error;

    if (add)
    {
        b->value += a.value;
        if ((a.rflag && !b->rflag) || (!a.rflag && b->rflag)) b->rflag = true;
        else if (!a.rflag && !b->rflag) b->rflag = false;
        else
            error = set_err(error, "Cannot add two relative values.");
    }
    else
    {
        b->value -= a.value;
        if (a.rflag && b->rflag) b->rflag = false;
        else if (!a.rflag && b->rflag) b->rflag = true;
        else if (!a.rflag && !b->rflag) b->rflag = false;
        else
            error = set_err(error ,"It is not possible to do absolute - relative.");
    }

    return error;
}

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
err_t exp_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt, extrn_exp* extrn_symbol)
{
    err_t error;
    if (exp_str[0] == '=')
    {
        error = literal_parse(exp_str, lt);
        evaluated_exp->adrMode = AddressMode::error;
        evaluated_exp->index = false;
        evaluated_exp->rflag = false;
        evaluated_exp->value = 0;
    }
    else
        error = non_literal_parse(exp_str, st, evaluated_exp, extrn_symbol);
    return error;
}

/********************************************************************
*** FUNCTION literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a literal expression ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : @param lt The literal table to add a literal expression to ***
*** RETURN : err_t ***
********************************************************************/
err_t literal_parse(string exp_str, LT* lt)
{
    err_t error;

    lt_entry new_entry;
    new_entry.literal_name=exp_str;
    new_entry.address=0;

    error = literal_operand_parse(exp_str.substr(1), new_entry.value);
    
    new_entry.byte_length = new_entry.value.length() / 2;
    //Add to literal table
    lt->AppendNode(new_entry);

    return error;
}

/********************************************************************
*** FUNCTION literal_parse ***
*********************************************************************
*** DESCRIPTION : Parses a literal expression. ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : @param value The value of the literal. ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t literal_operand_parse(string exp_str, string& value)
{
    err_t error;

    bool hex_mode;

    //Check the type of literal
    if (exp_str[0] == 'x' || exp_str[0] == 'X') hex_mode = true;
    else if (exp_str[0] == 'c' || exp_str[0] == 'C') hex_mode = false;
    else
        error = set_err(error, exp_str.substr(0, 1) + " is not a valid literal type.");
    //Check if the next character is a '
    if (exp_str[1] != '\'')
        error = set_err(error, exp_str.substr(1, 1) + " must be a '.");

    bool parsing = true;
    int index = 2;
    value = "";
    
    //Get Literal Data
    while (index < exp_str.length() && parsing)
    {
        if (exp_str[index] == '\'') parsing = false;
        else
        {
            value.push_back(exp_str[index]);
            index += 1;
        }
    }
    if (index == exp_str.length())
        error = set_err(error, "There was no closing ' for the literal.");

    //Convert Literal Data
    if (hex_mode)
    {
        if (value.length() % 2 == 1) 
            value.insert(0, "0");
    }
    else
        value = stringToAsciiBytes(value);

    return error;
}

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
err_t non_literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp, extrn_exp* extrn_symbols)
{
    err_t error;

    //Initialize index bool
    evaluated_exp->index = false;
    
    //Determine the addressing mode (simple, immediate, or indirect)
    char first_char = exp_str[0];
    int index = 0;
    //Indirect
    if (first_char == '@')
    {
        evaluated_exp->adrMode = AddressMode::indirect;
        index = 1;
    }
    //Immediate
    else if (first_char == '#')
    {
        evaluated_exp->adrMode = AddressMode::immediate;
        index = 1;
    }
    //Simple
    else if (isalpha(first_char) || isdigit(first_char))
    {
        evaluated_exp->adrMode = AddressMode::simple;
    }
    //Error
    else
        error = set_err(error, "Invalid first character for non-literal expression.");

    //Parse the next subexpression
    error |= parse_subexpression(exp_str, st, evaluated_exp, &index, extrn_symbols);

    //If the next character is a , followed by an X and we are at the end of the string. Set indexing to true.
    if (exp_str[index] == ',' && exp_str[index+1] == 'x')
    {
        evaluated_exp->index = true;
    }
    //If the next character is a + or -, then attempt to parse next subexpression and do addition or subtraction.
    else if (index < exp_str.length() && (exp_str[index] == '+' || exp_str[index] == '-'))
    {
        bool add = (exp_str[index] == '+');
        extrn_symbols->extrn2Add = add;

        exp_eval sub_exp = *evaluated_exp;
        index += 1; //Move forward pass the + or -
        error |= parse_subexpression(exp_str, st, &sub_exp, &index, extrn_symbols);
        error |= combineExpressions(sub_exp, evaluated_exp, add);

        //Check if index to set true
        if (exp_str[index] == ',' && exp_str[index+1] == 'x')
        {
            evaluated_exp->index = true;
        }
    }
    
    return error;
}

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
err_t parse_subexpression(string exp_str, ST& st, exp_eval* evaluated_exp, int* index, extrn_exp* extrn_symbols)
{
    err_t error;
    
    string sub_exp_str = "";
    bool alpha_flag = false;
    bool parsing = true; 
    //While we have not reached the end of the expression and we have not reached the end of the subexpression
    while (*index < exp_str.length() && parsing)
    {
        char current_char = exp_str[*index]; //Get current char
        if (isalpha(current_char)) alpha_flag = true; //Check if it is alphabetic
        if (current_char == '+' || current_char == '-' || current_char == ',') parsing = false; //Check if subexpression is complete
        else 
        {
            sub_exp_str.push_back(current_char); //Add current char to sub_exp_str if not a non subexpression character.
            *index += 1; //Add 1 to the current index
        }
    }

    //If the alpha_flag was set, then the subexpression must be a symbol
    if (alpha_flag)
    {
        string symbol = "";
        error |= st.IsValidSymbol(sub_exp_str, &symbol);
        if (!error.err_flag) //If symbol is valid, then perform lookup
        {
            st_entry st_output;
            bool in_st = st.Lookup(symbol, &st_output);
            if (in_st) //If symbol was in the table, then set the evaluated_exp values.
            {
                evaluated_exp->rflag = st_output.rflag;
                evaluated_exp->value = st_output.value;
                //If the symbol was extrn, then add to extrn_symbols.
                if (st_output.eFlag && extrn_symbols->extrn1)
                {
                    extrn_symbols->extrnSymbol2 = st_output;
                    extrn_symbols->extrn2 = true;
                }
                else if (st_output.eFlag)
                {
                    extrn_symbols->extrnSymbol1 = st_output;
                    extrn_symbols->extrn1 = true;
                }
            }
            else
                error |= set_err(error, sub_exp_str + " is not defined.");
        }
        else
            error |= set_err(error, sub_exp_str + " is not a valid symbol.");
    }
    else
    {
        evaluated_exp->rflag = false;
        try
        {
            evaluated_exp->value = stoi(sub_exp_str);
        }
        catch(invalid_argument const& e)
        {
            error |= set_err(error, sub_exp_str + " is an invalid value. Must be an integer.");
        }
    }

    return error;
}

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
err_t format2_parse(string exp_str, ST& rst, exp_eval* evaluated_exp)
{
    err_t error;
    evaluated_exp->value = 0;
    int comma_location = exp_str.find(',');

    string leftExp, rightExp;
    bool commaHere = comma_location != string::npos;
    if (commaHere)
    {
        leftExp = exp_str.substr(0,comma_location);
        rightExp = exp_str.substr(comma_location+1);
    }
    else
        leftExp = exp_str;

    st_entry out;
    if (!rst.Lookup(leftExp, &out))
        error = set_err(error, leftExp + " is not a register.");
    else
        evaluated_exp->value = (out.value << 4);
    
    if (commaHere && !rst.Lookup(rightExp, &out))
        error = set_err(error, rightExp + " is not a register.");
    else if (commaHere)
        evaluated_exp->value += out.value;

    return error;
}