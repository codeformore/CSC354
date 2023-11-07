/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Contains code for maintaining modification records
for dumping at end of object file. ***
*** EXPORTED FUNCTIONALITY : 
* function
********************************************************************/
#ifndef _MRT_H
#define _MRT_H

#include <string>
#include <fstream>
using namespace std;

struct MRT_node_t
{
    string record;
    MRT_node_t* next = nullptr;
};


class MRT
{
private:
    MRT_node_t* head;

public:
    /********************************************************************
    *** FUNCTION AddRecord ***
    *********************************************************************
    *** DESCRIPTION : Adds a new modification record given the information needed. ***
    *** INPUT ARGS : int start_adr - The starting address
                    int length_half_bytes - The length in half bytes
                    bool add - True for add. False for subtract
                    string symbol - The symbol to use in modification ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : void ***
    ********************************************************************/
    void AddRecord(int start_adr, int length_half_bytes, bool add, string symbol);

    /********************************************************************
    *** FUNCTION DumpRecords ***
    *********************************************************************
    *** DESCRIPTION : Dumps the Modification Records stored in the table
    into the given file handle. ***
    *** INPUT ARGS : ofstream & fileHandle - The file handle to dump records to. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : void ***
    ********************************************************************/
    void DumpRecords(ofstream& fileHandle);

    /********************************************************************
    *** FUNCTION PrintRecords ***
    *********************************************************************
    *** DESCRIPTION : Prints all the modifications records to cout ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : void ***
    ********************************************************************/
    void PrintRecords();

    /********************************************************************
    *** FUNCTION Modification Record Table ***
    *********************************************************************
    *** DESCRIPTION : (Copy Constructor) Creates a new ModificationRecordTable
    given another ModificationRecordTable object. ***
    *** INPUT ARGS : const MRT & mrt - The ModificationRecordTable object to copy from. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    MRT(const MRT & mrt);

    /********************************************************************
    *** FUNCTION ModificationRecordTable ***
    *********************************************************************
    *** DESCRIPTION : Default Constructor. Creates a new ModificationRecordTable
     with no nodes ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	MRT() { head = nullptr; }

    /********************************************************************
    *** FUNCTION ModificationRecordTable ***
    *********************************************************************
    *** DESCRIPTION : (Destructor) Frees the memory allocated for the list. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
    ~MRT();
};

#endif