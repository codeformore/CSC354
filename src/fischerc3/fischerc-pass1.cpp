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
#include "fischerc-stio.hpp"
#include "fischerc-exp-parse.hpp"
#include "ot.hpp"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm>
#include <stdexcept>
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
        error = set_err(error, "There was nothing in the file!", "", true);
        cerr << endl << to_string(error) << endl << endl;
        return error.err_flag;
    }

    //Parse first line if success
    error.line = line;
    line_parse_data_p1_t line_data;
    error |= parse_line_p1(line, &line_data);
    int loc_ctr = 0;
    int start_address = 0;
    //If START directive found, then set loc_ctr to expression
    if (line_data.operation == "start")
    {
        //Try to parse the starting address
        if (parse_integer_operand(line_data.expression, start_address))
        {
            error = set_err(error, line_data.expression + " is not a valid starting address.", line, true);
            cerr << endl << to_string(error) << endl << endl;
        }
        //If there is a label, add it
        if (line_data.has_label)
        {
            st_entry entry;
            entry.symbol = line_data.label;
            entry.rflag = true;
            entry.value = start_address;
            error |= st.Insert(entry);
        }
        //Set loc_ctr to start address
        loc_ctr = start_address;
        //Write Line
        outFile << setfill('0') << setw(5) << hex << loc_ctr << "   " << line << endl;
        //Read and parse next line
        error.line_num++;
        if (!getline(inFile, line))
        {
            error = set_err(error, "Only the start line in the file.", line, true);
            cerr << endl << to_string(error) << endl << endl;
        }
        error |= parse_line_p1(line, &line_data);
        error.line = line;
    }

    bool end_reached = false;
    bool error_occurred = error.err_flag;
    //While there is not a critical error and the end of the file has not been reached
    while (!error.crit_err && !end_reached)
    {   
        //If this is a not a comment line, then process this line.
        if (!line_data.comment_line)
        {
        //If the line has a label
        if (line_data.has_label)
        {
            st_entry entry;
            bool sym_found = st.Lookup(line_data.label, &entry);
            if (sym_found)
                error = set_err(error, line_data.label + " is already defined.", line);
            else
            {
                entry.symbol = line_data.label;
                if (line_data.operation == "equ")
                {
                    entry.rflag = false;
                    if (parse_integer_operand(line_data.expression, entry.value))
                    {
                        error = set_err(error, line_data.expression + " is not a valid constant for a symbol.", line);
                        entry.value = loc_ctr;
                    }
                }
                else
                {
                    entry.rflag = true;
                    entry.value = loc_ctr;
                }
                error |= st.Insert(entry);
            }
        }

        //Resolve directive or instruction
        bool f4_type = line_data.operation[0] == '+';
        string search = f4_type ? line_data.operation.substr(1) : line_data.operation; //If type 4, remove + for search
        opcode_t instr_op = OT::Search(search);
        if (f4_type && instr_op.format != 3) //If found, but not a type 4 instruction, throw error
            error = set_err(error, search + " is not a valid format 4 instruction.", line);
        if (f4_type)
            instr_op.format = 4;
        
        //If instruction was found, update location counter. Otherwise, attempt to resolve assembly directive.
        if (instr_op.format != 0)
        {
            //Parse literal operand if there is one
            if (line_data.expression[0] == '=')
            {
                error |= literal_parse(line_data.expression, &lt); //Update to use err_t handling
            }
            //Write line out
            outFile << setfill('0') << setw(5) << hex << loc_ctr << "   " << line << endl;
            //Update loc_ctr
            loc_ctr += instr_op.format;
        }
        else {
            outFile << setfill('0') << setw(5) << hex << loc_ctr << "   " << line << endl;
            error |= resolve_assembly_directive_p1(line_data.operation, line_data.expression, loc_ctr, &st);
        }
        } //End line processing

        //Report error if there is one.
        error_occurred |= error.err_flag;
        if (error.err_flag)
        {
            cerr << to_string(error) << endl << endl;
            error.err_flag = false;
        }
        
        //Read next line
        error.line_num++;
        if (!getline(inFile, line))
            end_reached = true;
        error |= parse_line_p1(line, &line_data);
        error.line = line;

        if (line_data.operation == "end")
        {
            end_reached = true;
            outFile << setfill('0') << setw(5) << hex << loc_ctr << "   " << line << endl;
            lt.CalculateAddresses(loc_ctr);
        }

    }

    return error.err_flag;
}

/********************************************************************
*** FUNCTION resolve_assembly_directive_p1 ***
*********************************************************************
*** DESCRIPTION : Resolves an assembly directive in pass 1 ***
*** INPUT ARGS : string operation - the possible assembly directive
                 string expression - the expression associated with the operation
                 err_t error - the error object ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : int& loc_ctr - The location counter variable
                  ST* st - The symbol table ***
*** RETURN : err_t ***
********************************************************************/
err_t resolve_assembly_directive_p1(string operation, string expression, int& loc_ctr, ST* st)
{
    err_t error;
    if (operation == "byte")
    {
        if (expression[0] == 'X')
            loc_ctr += (expression.length() - 2) / 2;
        else if (expression[0] == 'C')
            loc_ctr += expression.length() - 3;
        else
            error = set_err(error, expression + " is an invalid literal operand.", "");
    }

    else if (operation == "word")
    {
        loc_ctr += 3;
    }

    else if (operation == "resb")
    {
        int num_bytes = 0;
        if (parse_integer_operand(expression, num_bytes))
            error = set_err(error, expression + " is not an integer operand.", "");
        loc_ctr += num_bytes;
    }

    else if (operation == "resw")
    {
        int num_words = 0;
        if (parse_integer_operand(expression, num_words))
            error = set_err(error, expression + " is not an integer operand.");
        loc_ctr += 3*num_words;
    }

    else if (operation == "extref")
    {
        int index = 0;
        while (index < expression.length())
        {
            //Get next symbol
            string next_symbol;
            int start = index;
            while (index < expression.length() && expression[index] != ',') index++;
            next_symbol = expression.substr(start, index - start);

            //Insert into symbol table
            //IsValidSymbol and st.Lookup(next_symbol)
            st_entry new_entry;
            if (st->Lookup(next_symbol, &new_entry))
                error = set_err(error, next_symbol + " is already defined");
            else
            {
                new_entry.eFlag = true;
                new_entry.rflag = false;
                new_entry.symbol = next_symbol;
                new_entry.value = 0;
                st->Insert(new_entry);
            }
        }
    }

    else if (operation != "base" && operation != "extdef" && operation != "equ")
        error = set_err(error, operation + " is not a valid assembly directive or instruction.", "");

    return error;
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
        line_data->comment_line = true;
        return error;
    }

    //Token 2
    error |= read_next_token(line, index, token_read, line_data->expression);
    if (error.err_flag == true) return error;
    else if (!token_read)
        return set_err(error, "Only 1 token read on this line.", line);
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