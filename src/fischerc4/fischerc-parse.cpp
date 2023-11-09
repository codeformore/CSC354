/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains various parsing functions ***
*** EXPORTED FUNCTIONALITY : 
* read_next_token - Will move through whitespace, then read the token.
********************************************************************/

#include "fischerc-parse.hpp"
#include <cctype>
#include <algorithm>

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
        error = set_err(error, "There is an open quote.", line);
    
    //Determine if a token was read
    if (index - start == 0)
        token_read = false;
    else
    {
        token = line.substr(start, index - start);
        transform(token.begin(), token.end(), token.begin(), [](unsigned char c){ return std::tolower(c); });
        token_read = true;
    }

    return error;
}

/********************************************************************
*** FUNCTION read_next_symbol ***
*********************************************************************
*** DESCRIPTION : Will move through any commas, then read the token. ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : string& token - The token read
                  bool& token_read - Was the token found ***
*** IN/OUT ARGS : int& index - The current index in the line.
Returns the index after the last character in token read ***
*** RETURN : void ***
********************************************************************/
void read_next_symbol(string line, int& index, bool& token_read, string& token)
{
    //Read until first non-comma character
    while (index < line.length() && line[index] == ',') index++;

    int start = index;
    //Read until we reach a comma or line ends
    while ((index < line.length() && line[index] != ','))
        index++;
    
    //Determine if a token was read
    if (index - start == 0)
        token_read = false;
    else
    {
        token = line.substr(start, index - start);
        transform(token.begin(), token.end(), token.begin(), [](unsigned char c){ return std::tolower(c); });
        token_read = true;
    }
}