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
*** DESCRIPTION : Turns a string into ascii code array of uint8_t. ***
*** INPUT ARGS : @param s The string to convert ***
*** OUTPUT ARGS : @param out The place to store the uint8_t ***
*** IN/OUT ARGS : NA ***
*** RETURN : void ***
********************************************************************/
void stringToAsciiBytes(string s, uint8_t* out)
{
    int ret_val = 0;
    for (int i = 0; i < s.length(); i++)
    {
        out[i] = uint8_t(s[i]);
    }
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
    ret_val += to_string(ee.indirect);
    ret_val += "\t\t";
    ret_val += to_string(ee.immediate);
    return ret_val;
}

/********************************************************************
*** FUNCTION operator+ ***
*********************************************************************
*** DESCRIPTION : Adds an expression to another expression. You should
only add expressions with the same immediate, index, and indirect flags
set. ***
*** INPUT ARGS : @param a left side
                 @param b right side ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : exp_eval ***
********************************************************************/
exp_eval operator+(const exp_eval &a, const exp_eval &b)
{
    exp_eval ret_val;
    ret_val.immediate = a.immediate;
    ret_val.index = a.index;
    ret_val.indirect = a.indirect;
    ret_val.value = a.value + b.value;

    if ((a.rflag && !b.rflag) || (!a.rflag && b.rflag)) ret_val.rflag = true;
    else if (!a.rflag && !b.rflag) ret_val.rflag = false;
    else
    {
        cerr << "Cannot add two relative values." << endl;
    }

    return ret_val;
}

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
exp_eval operator-(const exp_eval &a, const exp_eval &b)
{
    exp_eval ret_val;
    ret_val.immediate = a.immediate;
    ret_val.index = a.index;
    ret_val.indirect = a.indirect;
    ret_val.value = a.value - b.value;

    if (a.rflag && b.rflag) ret_val.rflag = false;
    else if (a.rflag && !b.rflag) ret_val.rflag = true;
    else if (!a.rflag && !b.rflag) ret_val.rflag = false;
    else
    {
        cerr << "It is not possible to do absolute - relative." << endl;
    }

    return ret_val;
}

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
bool exp_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt)
{
    bool error_flag;
    if (exp_str[0] == '=')
        error_flag = literal_parse(exp_str, st, evaluated_exp, lt);
    else
        error_flag = non_literal_parse(exp_str, st, evaluated_exp);
    return error_flag;
}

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
bool literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp, LT* lt)
{
    bool error_flag = false;
    bool hex_mode;

    lt_entry new_entry;
    new_entry.literal_name=exp_str;
    new_entry.address=0;

    //Check the type of literal
    if (exp_str[1] == 'X') hex_mode = true;
    else if (exp_str[1] == 'C') hex_mode = false;
    else
    {
        error_flag = true;
        cerr << exp_str[1] << " is not a valid literal type." << endl;
    }

    //Check if the next character is a '
    if (exp_str[2] != '\'')
    {
        error_flag = true;
        cerr << exp_str[2] << " must be a '." << endl;
    }
    
    //Calculate number of bytes needed for the literals
    if (hex_mode) new_entry.byte_length = (exp_str.length() - 3) / 2;
    else new_entry.byte_length = exp_str.length() - 4;

    new_entry.value = new uint8_t[new_entry.byte_length];

    bool parsing = true;
    int index = 3;
    string literal_data = "";
    
    //Get Literal Data
    while (index < exp_str.length() && parsing)
    {
        if (exp_str[index] == '\'') parsing = false;
        else
        {
            literal_data.push_back(exp_str[index]);
            index += 1;
        }
    }
    if (index == exp_str.length())
    {
        error_flag = true;
        cerr << "There was no closing ' for the literal " << exp_str << endl;
    }

    //Convert Literal Data
    if (hex_mode)
    {
        try
        {
            if (literal_data.length() % 2 == 1) 
                literal_data.insert(0, 1, '0');
            for (int i = 0; i < literal_data.length()/2 ; i++)
            {
                new_entry.value[i] = hexctouint8(literal_data[2*i+1]);
                new_entry.value[i] += hexctouint8(literal_data[2*i]) * 16;
            }
        }
        catch(invalid_argument const& e)
        {
            error_flag = true;
            cerr << literal_data << " is invalid data. Must be hex." << endl;
        }
    }
    else
    {
        stringToAsciiBytes(literal_data, new_entry.value);
    }
    
    //Add to literal table
    lt->AppendNode(new_entry);

    evaluated_exp->value = 0; //Unsure what to set for the value.
    evaluated_exp->rflag = false;
    evaluated_exp->immediate = false;
    evaluated_exp->index = false;
    evaluated_exp->indirect = false;

    return error_flag;
}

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
bool non_literal_parse(string exp_str, ST& st, exp_eval* evaluated_exp)
{
    bool error_flag = false;

    //Initialize index bool
    evaluated_exp->index = false;
    
    //Determine the addressing mode (simple, immediate, or indirect)
    char first_char = exp_str[0];
    int index = 0;
    //Indirect
    if (first_char == '@')
    {
        evaluated_exp->indirect = true;
        evaluated_exp->immediate = false;
        index = 1;
    }
    //Immediate
    else if (first_char == '#')
    {
        evaluated_exp->indirect = false;
        evaluated_exp->immediate = true;
        index = 1;
    }
    //Simple
    else if (isalpha(first_char) || isdigit(first_char))
    {
        evaluated_exp->indirect = false;
        evaluated_exp->immediate = false;
    }
    //Error
    else
    {
        error_flag = true;
        cerr << "Invalid first character for non-literal expression." << endl;
    }

    //Parse the next subexpression
    error_flag |= parse_subexpression(exp_str, st, evaluated_exp, &index);

    //If the next character is a , followed by an X and we are at the end of the string. Set indexing to true.
    if (index == exp_str.length()-2 && exp_str[index] == ',' && exp_str[index+1] == 'X')
    {
        evaluated_exp->index = true;
    }
    //If the next character is a + or -, then attempt to parse next subexpression and do addition or subtraction.
    else if (index < exp_str.length() && (exp_str[index] == '+' || exp_str[index] == '-'))
    {
        bool add = (exp_str[index] == '+');

        exp_eval sub_exp = *evaluated_exp;
        index += 1; //Move forward pass the + or -
        error_flag |= parse_subexpression(exp_str, st, &sub_exp, &index);
        if (add) *evaluated_exp = *evaluated_exp + sub_exp;
        else *evaluated_exp = *evaluated_exp - sub_exp;
    }
    
    return error_flag;
}

/********************************************************************
*** FUNCTION parse_subexpression ***
*********************************************************************
*** DESCRIPTION : Parses a subexpression determining if it is a symbol
or an absolute value. ***
*** INPUT ARGS : @param exp_str The non-literal expression string. ***
*** OUTPUT ARGS : @param sub_exp_eval The output of subexpression eval. ***
*** IN/OUT ARGS : @param index The index to update moving through the subexpression. ***
*** RETURN : bool Error Flag ***
********************************************************************/
bool parse_subexpression(string exp_str, ST& st, exp_eval* evaluated_exp, int* index)
{
    bool error_flag = false;
    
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
        bool valid_symbol = isValidSymbol(sub_exp_str, &symbol, 0, ""); //Check if symbol is valid
        if (valid_symbol) //If symbol is valid, then perform lookup
        {
            st_entry st_output;
            bool in_st = st.Lookup(symbol, &st_output);
            if (in_st) //If symbol was in the table, then set the evaluated_exp values.
            {
                evaluated_exp->rflag = st_output.rflag;
                evaluated_exp->value = st_output.value;
            }
            else
            {
                error_flag = true;
                cerr << sub_exp_str << " is not defined." << endl;
            }
        }
        else
        {
            error_flag = true;
            cerr << sub_exp_str << " is not a valid symbol." << endl;
        }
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
            error_flag = true;
            cerr << sub_exp_str << "is an invalid value. Must be an integer.\n";
        }
    }

    return error_flag;
}