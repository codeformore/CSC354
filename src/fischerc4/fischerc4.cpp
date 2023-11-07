/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 3 ***
*** DUE DATE : 10/25/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : The full complete assembler ***
********************************************************************/
#include "fischerc-st.hpp"
#include "fischerc-lt.hpp"
#include "fischerc-pass1.hpp"
#include "fischerc-pass2.hpp"
#include "err.hpp"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

const string TITLE = 
R"(  _____ _____ _____     ____   ________                                   _     _           
 / ____|_   _/ ____|   / /\ \ / /  ____|     /\                          | |   | |          
| (___   | || |       / /  \ V /| |__       /  \   ___ ___  ___ _ __ ___ | |__ | | ___ _ __ 
 \___ \  | || |      / /    > < |  __|     / /\ \ / __/ __|/ _ \ '_ ` _ \| '_ \| |/ _ \ '__|
 ____) |_| || |____ / /    / . \| |____   / ____ \\__ \__ \  __/ | | | | | |_) | |  __/ |   
|_____/|_____\_____/_/    /_/ \_\______| /_/    \_\___/___/\___|_| |_| |_|_.__/|_|\___|_|   )";

/********************************************************************
*** FUNCTION change_extension ***
*********************************************************************
*** DESCRIPTION : Changes the given file name's extension. ***
*** INPUT ARGS : string new_extension - the new extension to use without the . ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : string file_string - the file_string to change. ***
*** RETURN : string ***
********************************************************************/
string change_extension(string file_string, string new_extension);

int main(int argc, char* argv[])
{

    cout << TITLE << endl;

    for (int file_num = 1; file_num < argc; file_num++)
    {
        cout << setfill('=') << setw(92) << '=' << endl;
        cout << "File " + to_string(file_num) + ": " + argv[file_num] << endl;

        //Open the file
        ifstream inFile;
        inFile.open(argv[file_num]);
        if (!inFile.is_open())
            cerr << argv[file_num] << " was not found." << endl;

        //Create the intermediate file
        ofstream outFile;
        outFile.open(change_extension(argv[file_num], ".int"));
        if (!outFile.is_open())
            cerr << change_extension(argv[file_num], ".int") << " was not able to be created." << endl;
        
        //Create symbol and literal tables
        ST st;
        LT lt;

        //Start pass 1
        bool pass1_fail = pass1(inFile, outFile, st, lt, argv[file_num]);
        if (!pass1_fail)
            cout << "Pass 1 Complete" << endl;

        //Close files
        outFile.close();
        inFile.close();

        //Print the intermediate file for debug
        // cout << endl << "INTERMEDIATE FILE" << endl;
        // string line;
        // while (getline(intFile, line))
        //     cout << line << endl;

        // //Output Pass 1
        // cout << endl << "SYMBOL TABLE" << endl;
        // st.Traverse();
        // cout << endl << "LITERAL TABLE" << endl;
        // lt.DisplayList();
        // cout << endl;

        //Open intermediate file
        ifstream intFile;
        intFile.open(change_extension(argv[file_num], ".int"));
        if (!intFile.is_open())
            cerr << change_extension(argv[file_num], ".int") << " was not found." << endl;

        //Create the listing file
        ofstream listingFile;
        outFile.open(change_extension(argv[file_num], ".lst"));
        if (!outFile.is_open())
            cerr << change_extension(argv[file_num], ".lst") << " was not able to be created." << endl;
        
        //Create the object file
        ofstream objFile;
        outFile.open(change_extension(argv[file_num], ".obj"));
        if (!outFile.is_open())
            cerr << change_extension(argv[file_num], ".obj") << " was not able to be created." << endl;

        //Start pass 2
        bool pass2_fail = pass2(intFile, listingFile, objFile, st, lt, change_extension(argv[file_num], ".int"));
        
        //Close files
        intFile.close();
        listingFile.close();
        objFile.close();

        if (!pass2_fail)
        {
            cout << "Pass 2 Complete" << endl;
            remove(change_extension(argv[file_num], ".int").c_str());
        }
    }

}

string change_extension(string file_string, string new_extension)
{
    return file_string.substr(0,file_string.find_last_of('.')) + new_extension;
}