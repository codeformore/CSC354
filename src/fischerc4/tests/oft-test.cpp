/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Tests the OFT (Object File Handler) ***
********************************************************************/

#include "fischerc-oft.hpp"
#include "fischerc-st.hpp"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;

int main()
{
    OFT oft("oft-test.out");

    oft.CreateHeaderRecord("prog", 0, 14);

    ST st;
    st_entry new_entry;
    new_entry.symbol = "hi";
    new_entry.value = 16;
    st.Insert(new_entry);

    new_entry.symbol = "bye";
    new_entry.value = 32;
    st.Insert(new_entry);
    
    err_t error = oft.CreateDefineRecord("HI,BYE", st);
    if (error.err_flag)
        cout << to_string(error) << endl;
    oft.CreateReferenceRecord("TEST,GO", st);

    oft.AppendTextRecord("1234", 0);
    oft.AppendTextRecord("5678", 2);
    oft.AppendTextRecord("ABCD", 10);
    oft.AppendTextRecord("13F", 12);

    oft.CreateModificationRecord(3, "TEST", false, true);

    oft.Finalize(2);

}