/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Links and loads object code into memory ***
********************************************************************/

#include "fischerc-pass1.hpp"
#include "fischerc-pass2.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

const string TITLE = 
R"(  _____ _____ _____     ____   ________   _      _       _    _               _                     _           
 / ____|_   _/ ____|   / /\ \ / /  ____| | |    (_)     | |  (_)             | |                   | |          
| (___   | || |       / /  \ V /| |__    | |     _ _ __ | | ___ _ __   __ _  | |     ___   __ _  __| | ___ _ __ 
 \___ \  | || |      / /    > < |  __|   | |    | | '_ \| |/ / | '_ \ / _` | | |    / _ \ / _` |/ _` |/ _ \ '__|
 ____) |_| || |____ / /    / . \| |____  | |____| | | | |   <| | | | | (_| | | |___| (_) | (_| | (_| |  __/ |   
|_____/|_____\_____/_/    /_/ \_\______| |______|_|_| |_|_|\_\_|_| |_|\__, | |______\___/ \__,_|\__,_|\___|_|   
                                                                       __/ |                                    
                                                                      |___/                                     )";
const int MEMORY_LENGTH = 1600;

/********************************************************************
*** FUNCTION printMemory ***
*********************************************************************
*** DESCRIPTION : Prints the memory to cout ***
*** INPUT ARGS : string mem - The memory to print
                 progAddr - The starting address of the program in mem ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void ***
********************************************************************/
void printMemory(string mem, int progAddr);


int main(int argc, char* argv[])
{
    cout << TITLE << endl;

    //Get Prog Address from OS
    int progAddr = 0x2200;
    int csaddr = progAddr;
    
    //Create estab
    ST estab;

    //Pass 1
    cout << "PASS 1" << endl;
    for (int file_num = 1; file_num < argc; file_num++)
    {
        cout << setfill('=') << setw(92) << '=' << endl;
        cout << "File " + to_string(file_num) + ": " + argv[file_num] << endl;

        //Open the file
        ifstream inFile;
        inFile.open(argv[file_num]);
        if (!inFile.is_open())
            cerr << argv[file_num] << " was not found." << endl;
        
        //Read H record
        string line;
        getline(inFile, line);
        int cslth = stoi(line.substr(13,6), 0 , 16);
        st_entry prog_symbol;
        prog_symbol.value = csaddr;
        prog_symbol.symbol = trim_whitespace(line.substr(1,5));
        estab.Insert(prog_symbol);
        
        //Pass 1
        pass1(csaddr, estab, inFile);
        inFile.close();

        csaddr += cslth;

        cout << "Current ESTAB" << endl;
        estab.Traverse();
        cout << endl;
    }

    //Create Memory
    string mem;
    mem.resize(MEMORY_LENGTH, '?');

    //Pass 2
    cout << "PASS 2" << endl;
    csaddr = progAddr;
    int execStart = progAddr;
    for (int file_num = 1; file_num < argc; file_num++)
    {
        cout << setfill('=') << setw(92) << '=' << endl;
        cout << "File " + to_string(file_num) + ": " + argv[file_num] << endl;

        //Open the file
        ifstream inFile;
        inFile.open(argv[file_num]);
        if (!inFile.is_open())
            cerr << argv[file_num] << " was not found." << endl;
        
        //Read H record
        string line;
        getline(inFile, line);
        int cslth = stoi(line.substr(13,6), 0 , 16);
        
        //Pass 2
        int startAddr = pass2(progAddr, csaddr, estab, inFile, mem);
        if (startAddr != -1)
            execStart = startAddr;

        csaddr += cslth;
    }

    cout << endl << "LINKER/LOADER COMPLETE" << endl << "Memory:" << endl;
    printMemory(mem, progAddr);
    cout << endl << "Execution begins at address " << hex << right << setfill('0') << setw(5) << execStart << endl;
}

/********************************************************************
*** FUNCTION printMemory ***
*********************************************************************
*** DESCRIPTION : Prints the memory to cout ***
*** INPUT ARGS : string mem - The memory to print
                 progAddr - The starting address of the program in mem ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void ***
********************************************************************/
void printMemory(string mem, int progAddr)
{
    cout << "        0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f" << endl;
    int lineAddr = progAddr;
    for (int row = 0; row < MEMORY_LENGTH/32; row++)
    {
        //Print line number
        cout << setfill('0') << hex << right << setw(5) << lineAddr << "  ";
        for (int col = 0; col < 16; col++)
            cout << mem.substr(row*32 + col*2,2) << " ";
        cout << endl;
        lineAddr += 16;
    }
}