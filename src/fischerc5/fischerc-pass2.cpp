/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains pass 2 functions of the linker/loader ***
*** EXPORTED FUNCTIONALITY : 
* 
********************************************************************/

#include "fischerc-pass2.hpp"
#include "fischerc-pass1.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

/********************************************************************
*** FUNCTION pass2 ***
*********************************************************************
*** DESCRIPTION : Performs pass 2 of the linker/loader on 1 file ***
*** INPUT ARGS : int progAddr - The address of the program in mem
                 int csaddr - The address of the current control section ***
*** OUTPUT ARGS : ST& estab - The external symbol table generated ***
*** IN/OUT ARGS : ifstream& inFile - The input file handle
                  string& mem - The memory ***
*** RETURN : int - starting address ***
********************************************************************/
int pass2(int progAddr, int csaddr, ST& estab, ifstream& inFile, string& mem)
{
    string line;
    bool end_reached = false;
    int startAddr = -1;

    while (getline(inFile, line) && !end_reached)
    {
        if (line[0] == 'T' || line[0] == 't')
        {
            int specAddr = stoi(line.substr(1,6), 0, 16);
            int length = stoi(line.substr(7,2), 0, 16);
            mem.replace(2*(csaddr - progAddr + specAddr), 2*length, line.substr(9,2*length));
        }
        else if (line[0] == 'M' || line[0] == 'm')
        {
            int specAddr = stoi(line.substr(1,6), 0 ,16);
            int length = stoi(line.substr(7,2), 0, 16);
            bool add = line[9] == '+' ? true : false;
            st_entry out_symbol;
            if (estab.Lookup(trim_whitespace(line.substr(10,5)), &out_symbol))
            {
                //Calculate Modification
                int start_index = 2*(csaddr - progAddr + specAddr);
                start_index += length % 2 == 1 ? 1 : 0;
                int new_value = stoi(mem.substr(start_index, length), 0, 16) + (add ? out_symbol.value : -out_symbol.value);

                //Convert back to characters
                stringstream hexConverter;
                hexConverter << setfill('0') << hex << right << setw(length) << new_value;
                string hexVal = hexConverter.str();
                mem.replace(start_index, length, hexVal.length() > length ? hexVal.substr(hexVal.length()-length,hexVal.length()) : hexVal);
            }
            else
                cerr << line.substr(10,5) + " is not defined." << endl;
        }
        else if (line[0] == 'E' || line[0] == 'e')
        {
            //Is there are starting address?
            if (line.length() >= 3)
                startAddr = stoi(line.substr(1,6), 0, 16) + progAddr;
            end_reached = true;
        }
    }
    return startAddr;
}