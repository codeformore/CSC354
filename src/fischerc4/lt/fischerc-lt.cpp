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

#include "fischerc-lt.hpp"
#include <iostream>
using namespace std;

/********************************************************************
*** FUNCTION LiteralTable ***
*********************************************************************
*** DESCRIPTION : (Copy Constructor) Creates a new LiteralTable given another LiteralTable object. ***
*** INPUT ARGS : @param ll The LiteralTable object to copy from. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
LT::LT(const LT & il)
{
    
    head = new LTNode;
    LTNode* current_node_local = head;
    LTNode* prev_node_local = nullptr;
    LTNode* current_node_il = il.head;

    //Create Node for current list.
    //Copy Value to new node
    //Move both pointers forward

    while (current_node_il) 
    {

        current_node_local->next = new LTNode;
        current_node_local->value = current_node_il->value;

        //Move Pointers Forward
        prev_node_local = current_node_local;
        current_node_local = current_node_local->next;
        current_node_il = current_node_il->next;

    }
    prev_node_local->next = nullptr;

}

/********************************************************************
*** FUNCTION AppendNode ***
*********************************************************************
*** DESCRIPTION : Appends a node to the end of the list. ***
*** INPUT ARGS : @param new_value The value to append to the end of the list. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
void LT::AppendNode(lt_entry new_value)
{

    //Create New Node
    LTNode* new_node = new LTNode;
    new_node->value = new_value;
    new_node->next = nullptr;

    //Create Search Pointer
    LTNode* current_node = head;

    //If the list is empty
    if (head == nullptr) head = new_node;
    else
    {
        bool duplicate = false;

        //Find End of the List
        while (current_node->next != nullptr)
        {
            //If duplicate was found.
            if (current_node->value.literal_name == new_node->value.literal_name)
            {
                duplicate = true;
                break;
            }
            current_node = current_node->next;
        }

        if (current_node->value.literal_name == new_node->value.literal_name)
            duplicate = true;

        if (duplicate) //If duplicate, delete the new_node
            delete new_node;
        else //Attach new node
            current_node->next = new_node;

    }

}

/********************************************************************
*** FUNCTION AdrLookup ***
*********************************************************************
*** DESCRIPTION : Perform a lt lookup. ***
*** INPUT ARGS : @param name The literal to lookup. ***
*** OUTPUT ARGS : @param outAdr The address of literal. ***
*** IN/OUT ARGS : NA ***
*** RETURN : bool ***
********************************************************************/
bool LT::AdrLookup(string name, int& adr)
{
    bool found = false;
    LTNode* current_node = head;

    while (current_node != nullptr && current_node->value.literal_name != name)
        current_node = current_node->next;
    
    if (current_node->value.literal_name == name)
    {
        found = true;
        adr = current_node->value.address;
    }

    return found;
}

/********************************************************************
*** FUNCTION DisplayList ***
*********************************************************************
*** DESCRIPTION : Displays the values of the list in normal order. Separates each value with the specified delimiter. ***
*** INPUT ARGS : @param delimiter The string of characters to separate each value in the list. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
void LT::DisplayList(string delimiter)
{

    LTNode* current_node = head;

    cout << "Literal Name\t\tSize\tAddress\tValue" << endl;

    while (current_node != nullptr)
    {

        cout << to_string(current_node->value) << delimiter;
        current_node = current_node->next;

    }

}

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
int LT::CalculateAddresses(int end_adr)
{
    LTNode* current_node = head;

    while (current_node != nullptr)
    {

        current_node->value.address = end_adr;
        end_adr += current_node->value.byte_length;
        current_node = current_node->next;

    }

    return end_adr;
}

/********************************************************************
*** FUNCTION LiteralTable ***
*********************************************************************
*** DESCRIPTION : (Destructor) Frees the memory allocated for the list. ***
*** INPUT ARGS : NA ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : NA ***
********************************************************************/
LT::~LT() 
{

    LTNode* current_node = head;

    while (current_node != nullptr)
    { 

        current_node = current_node->next;
        delete head;
        head = current_node;

    }

}