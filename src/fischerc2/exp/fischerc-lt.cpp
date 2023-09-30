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
* DeleteNode - Deletes a node in the list whose value is the given value.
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
        //Find End of the List
        while (current_node->next != nullptr)
            current_node = current_node->next;

        //Attach new node
        current_node->next = new_node;
    }

}

/********************************************************************
*** FUNCTION DeleteNode ***
*********************************************************************
*** DESCRIPTION : Deletes a node in the list whose value is the given value. ***
*** INPUT ARGS : @param delete_value The value to delete from the list. ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : @return True if a node was deleted, false otherwise. ***
********************************************************************/
bool LT::DeleteNode(lt_entry delete_value)
{

    bool found = false;

    if (head == nullptr) return found;

    LTNode* current_node = head;
    LTNode* prev_node = head;

    if (head->value == delete_value)
    {
    
        current_node = head->next;
        delete head;
        head = current_node;
    
    }
    else
    {
        while (current_node && current_node->value != delete_value)
        {
        
            prev_node = current_node;
            current_node = current_node->next;
        
        }

        if (current_node)
        { 
            prev_node->next = current_node->next;
            delete current_node;
            found = true;
        }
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

    while (current_node != nullptr)
    {

        cout << to_string(current_node->value) << delimiter;
        current_node = current_node->next;

    }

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