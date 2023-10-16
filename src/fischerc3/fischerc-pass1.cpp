/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Pass 1 Functions ***
*** EXPORTED FUNCTIONALITY : 
* function
********************************************************************/
#include "fischerc-pass1.hpp"
#include <iostream>
#include <cctype>
using namespace std;

/********************************************************************
*** FUNCTION pass1 ***
*********************************************************************
*** DESCRIPTION : Pass 1 of the assembly process ***
*** INPUT ARGS : string file_name - The name of the file to process ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ifstream inFile - The input file handle
                  ofstream outFile - The output file handle
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass1(ifstream& inFile, ofstream& outFile, ST& st, LT& lt, string file_name)
{
    err_t error;
    error.file_name = file_name;
    error.line_num = 1;
    string line;
    //Try to read first line
    if (!getline(inFile, line))
    {
        error = set_err(error, "There was nothing in the file!", true);
        cout << to_string(error) << endl;
        return error.err_flag;
    }

    //Parse first line if success
    // parse_line_p1()
    int loc_ctr = 0;
    //If START directive found, then set loc_ctr to expression

    return error.err_flag;
}


/********************************************************************
*** FUNCTION parse_line_p1 ***
*********************************************************************
*** DESCRIPTION : Parses the given line for pass 1 information ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : line_parse_data_p1_t* line_data ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t parse_line_p1(string line, line_parse_data_p1_t* line_data)
{
    err_t error;
    int index = 0;
    bool token_read;
    line_data->has_label = false;
    line_data->comment_line = false;

    //Token 1
    error |= read_next_token(line, index, token_read, line_data->operation);
    if (error.err_flag == true) return error;
    else if (!token_read)
    {
        line_data->comment_line = line[index] == '.';
        return error;
    }

    //Token 2
    error |= read_next_token(line, index, token_read, line_data->expression);
    if (error.err_flag == true) return error;
    else if (!token_read)
        return set_err(error, "Only 1 token read on this line.");
    else if (line[index] == '.')
        return error;
    
    //Token 3
    string next_read;
    error |= read_next_token(line, index, token_read, next_read);
    if (error.err_flag == true || !token_read) return error;
    line_data->label = line_data->operation;
    line_data->operation = line_data->expression;
    line_data->expression = next_read;
    line_data->has_label = true;
    
    return error;
}


/********************************************************************
*** FUNCTION read_next_token ***
*********************************************************************
*** DESCRIPTION : Will move through whitespace, then read the token. ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : string& token - The token read
                  bool& token_read - Was the token found ***
*** IN/OUT ARGS : int& index - The current index in the line.
Returns the index after the last character in token read ***
*** RETURN : err_t ***
********************************************************************/
err_t read_next_token(string line, int& index, bool& token_read, string& token)
{
    err_t error;
    
    //Read until first non-whitespace character
    while (index < line.length() && isspace(line[index])) index++;

    int start = index;
    bool open_quote = false;
    //Read until the comment starts, we reach whitespace, or line ends
    while ((index < line.length() && line[index] != '.' && !isspace(line[index])))
    {
        //If find quote, then start reading quote contents
        if (line[index] == '\'') open_quote = true;
        //Read until the quote closes or we reach the end of the line
        while (open_quote && index < line.length())
            if (line[index] == '\'') open_quote = false;
        index++;
    }
    
    //If the quote was still open, then error
    if (open_quote)
        error = set_err(error, "There is an open quote.");
    
    //Determine if a token was read
    if (index - start == 0)
        token_read = false;
    else
    {
        token = line.substr(start, index - start);
        token_read = true;
    }

    return error;
}