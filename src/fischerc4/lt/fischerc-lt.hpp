/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 2 ***
*** DUE DATE : 10/04/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : A Literal Expression Linked List ***
*** EXPORTED FUNCTIONALITY : 
* AppendNode - Appends a node to the end of the list.
* DisplayList - Displays the values of the list in normal order. Separates each value with the specified delimiter.
********************************************************************/

#ifndef _LT_H
#define _LT_H

#include "fischerc-lt-entry.hpp"
#include <string>
using namespace std;

struct LTNode
{
	LTNode* next = nullptr;
	lt_entry value;
};

class LT
{

private:
	LTNode* head; //Pointer to the first item in the list.

public:

    /********************************************************************
    *** FUNCTION LiteralTable ***
    *********************************************************************
    *** DESCRIPTION : Default Constructor. Creates a new LiteralTable with no nodes ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	LT() { head = nullptr; }

    /********************************************************************
    *** FUNCTION LiteralTable ***
    *********************************************************************
    *** DESCRIPTION : (Copy Constructor) Creates a new LiteralTable given another LiteralTable object. ***
    *** INPUT ARGS : @param ll The LiteralTable object to copy from. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	LT(const LT & ll);

    /********************************************************************
    *** FUNCTION AppendNode ***
    *********************************************************************
    *** DESCRIPTION : Appends a node to the end of the list. ***
    *** INPUT ARGS : @param new_value The value to append to the end of the list. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	void AppendNode(lt_entry new_value);

    /********************************************************************
    *** FUNCTION AdrLookup ***
    *********************************************************************
    *** DESCRIPTION : Perform a lt lookup. ***
    *** INPUT ARGS : @param name The literal to lookup. ***
    *** OUTPUT ARGS : @param outAdr The address of literal. ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : bool ***
    ********************************************************************/
	bool AdrLookup(string name, int& adr);

    /********************************************************************
    *** FUNCTION DisplayList ***
    *********************************************************************
    *** DESCRIPTION : Displays the values of the list in normal order. Separates each value with the specified delimiter. ***
    *** INPUT ARGS : @param delimiter The string of characters to separate each value in the list. ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	void DisplayList(string delimiter="\n");

    /********************************************************************
    *** FUNCTION CalculateAddresses ***
    *********************************************************************
    *** DESCRIPTION : Calculates the addresses of the literals given the
                        program's end address ***
    *** INPUT ARGS : @param end_adr The end address ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : int - Address after last literal ***
    ********************************************************************/
    int CalculateAddresses(int end_adr);

    /********************************************************************
    *** FUNCTION GetHead ***
    *********************************************************************
    *** DESCRIPTION : Gets the head of the linked list. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : LTNode* ***
    ********************************************************************/
    LTNode* GetHead() {return head;}

    /********************************************************************
    *** FUNCTION LiteralTable ***
    *********************************************************************
    *** DESCRIPTION : (Destructor) Frees the memory allocated for the list. ***
    *** INPUT ARGS : NA ***
    *** OUTPUT ARGS : NA ***
    *** IN/OUT ARGS : NA ***
    *** RETURN : NA ***
    ********************************************************************/
	~LT();

};
#endif