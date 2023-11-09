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

#include "fischerc-mrt.hpp"
#include <iomanip>
#include <sstream>
#include <iostream>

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
void MRT::AddRecord(int start_adr, int length_half_bytes, bool add, string symbol)
{
    //Create New Node
    MRT_node_t* new_node = new MRT_node_t;
    new_node->next = nullptr;

    stringstream new_record;
    new_record << "M^" << setfill('0') << setw(6) << hex << start_adr << "^" << setw(2) << length_half_bytes << "^";
    new_record << (add ? "+" : "-") << setfill(' ') << setw(6) << left << (symbol.length() > 6 ? symbol.substr(0,6) : symbol);
    new_node->record = new_record.str();

    //Create Search Pointer
    MRT_node_t* current_node = head;

    //If the list is empty
    if (head == nullptr) head = new_node;
    else
    {
        //Find End of the List
        while (current_node->next != nullptr)
            current_node = current_node->next;
        current_node->next = new_node;
    }

}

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
void MRT::DumpRecords(ofstream& fileHandle)
{

    MRT_node_t* current_node = head;

    while (current_node != nullptr)
    {

        fileHandle << current_node->record << endl;
        current_node = current_node->next;

    }

}

/********************************************************************
*** FUNCTION PrintRecords ***
*********************************************************************
*** DESCRIPTION : Prints all the modifications records to cout ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : void ***
********************************************************************/
void MRT::PrintRecords()
{
    
    MRT_node_t* current_node = head;

    while (current_node != nullptr)
    {

        cout << current_node->record << endl;
        current_node = current_node->next;

    }

}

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
MRT::MRT(const MRT & mrt)
{
    
    head = new MRT_node_t;
    MRT_node_t* current_node_local = head;
    MRT_node_t* prev_node_local = nullptr;
    MRT_node_t* current_node_mrt = mrt.head;

    //Create Node for current list.
    //Copy Value to new node
    //Move both pointers forward

    while (current_node_mrt) 
    {

        current_node_local->next = new MRT_node_t;
        current_node_local->record = current_node_mrt->record;

        //Move Pointers Forward
        prev_node_local = current_node_local;
        current_node_local = current_node_local->next;
        current_node_mrt = current_node_mrt->next;

    }
    prev_node_local->next = nullptr;

}

/********************************************************************
*** FUNCTION ModificationRecordTable ***
*********************************************************************
*** DESCRIPTION : (Destructor) Frees the memory allocated for the list. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
MRT::~MRT() 
{

    MRT_node_t* current_node = head;

    while (current_node != nullptr)
    { 

        current_node = current_node->next;
        delete head;
        head = current_node;

    }

}