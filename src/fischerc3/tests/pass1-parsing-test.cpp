/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Tests the parsing functions of pass 1. ***
********************************************************************/
#include "../err/err.hpp"
#include "../fischerc-pass1.hpp"
#include <iostream>

void print_parse_line_output(string line, line_parse_data_p1_t out, err_t error);

int main()
{

    line_parse_data_p1_t out;
    err_t error;

    string line = " \t hello lda #0 .Load 0 in accumulator.\n";
    error = parse_line_p1(line, &out);
    print_parse_line_output(line, out, error);

    line = "CLEAR X\n";
    error = parse_line_p1(line, &out);
    print_parse_line_output(line, out, error);

    line = " .Hello World\n";
    error = parse_line_p1(line, &out);
    print_parse_line_output(line, out, error);

    line = "awef\n";
    error = parse_line_p1(line, &out);
    print_parse_line_output(line, out, error);

    line = "  \n";
    error = parse_line_p1(line, &out);
    print_parse_line_output(line, out, error);

}

void print_parse_line_output(string line, line_parse_data_p1_t out, err_t error)
{
    cout << "Input:" << line;
    cout << "Error Flag: " << error.err_flag << endl;
    cout << "Comment Line: " << out.comment_line << " Has Label: " << out.has_label << endl;
    cout << "Label: " << out.label << endl;
    cout << "Operation: " << out.operation << endl;
    cout << "Expression: " << out.expression << endl << endl;
}