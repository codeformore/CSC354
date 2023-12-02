/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 5 ***
*** DUE DATE : 12/6/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Links and loads object code into memory ***
********************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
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

int main(int argc, char* argv[])
{
    cout << TITLE << endl;

    for (int file_num = 1; file_num < argc; file_num++)
    {
        cout << setfill('=') << setw(92) << '=' << endl;
        cout << "File " + to_string(file_num) + ": " + argv[file_num] << endl;

        //Open file
    }
}