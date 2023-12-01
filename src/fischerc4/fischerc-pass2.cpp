/********************************************************************
*** NAME : Caden Fischer ***
*** CLASS : CSC 354 ***
*** ASSIGNMENT : 4 ***
*** DUE DATE : 11/28/2023 ***
*** INSTRUCTOR : Dr. George Hamer ***
*********************************************************************
*** DESCRIPTION : Pass 2 Functions ***
*** EXPORTED FUNCTIONALITY : 

********************************************************************/

#include "fischerc-pass2.hpp"
#include "fischerc-pass1.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

/********************************************************************
*** FUNCTION pass2 ***
*********************************************************************
*** DESCRIPTION : Pass 2 of the assembly process ***
*** INPUT ARGS : string file_name - The name of the file to process
                 int prog_length - The length of the program ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : ifstream & inFile - The input file handle
                  ofstream & listingFile - The listing file handle
                  ofstream & objFileName - The object file name
                  ST& st - The symbol table
                  LT& lt - The literal table ***
*** RETURN : bool ***
********************************************************************/
bool pass2(ifstream& inFile, ofstream& listingFile, string objFileName, ST& st, LT& lt, string file_name, int prog_length)
{
    //Create register symbol table
    ST rst;
    st_entry next_in;
    next_in.symbol = "A"; next_in.value = 0; rst.Insert(next_in); //A = 0
    next_in.symbol = "X"; next_in.value = 1; rst.Insert(next_in); //X = 1
    next_in.symbol = "L"; next_in.value = 2; rst.Insert(next_in); //L = 2
    next_in.symbol = "B"; next_in.value = 3; rst.Insert(next_in); //B = 3
    next_in.symbol = "S"; next_in.value = 4; rst.Insert(next_in); //S = 4
    next_in.symbol = "T"; next_in.value = 5; rst.Insert(next_in); //T = 5
    next_in.symbol = "F"; next_in.value = 6; rst.Insert(next_in); //F = 6
    next_in.symbol = "PC"; next_in.value = 8; rst.Insert(next_in); //PC = 8
    next_in.symbol = "SW"; next_in.value = 9; rst.Insert(next_in); //SW = 9

    //Define Error, Line, and OFT
    err_t error;
    error.file_name = file_name;
    error.line_num = 1;
    string line;
    OFT objFile(objFileName);

    //Get first line
    if (!getline(inFile, line))
    {
        error = set_err(error, "There was nothing in the file!", "", true);
        cerr << endl << to_string(error) << endl << endl;
        return error.err_flag;
    }

    //Write Header Record
    error.line = line;
    line_parse_data_p2_t line_data;
    error |= parse_line_p2(line, &line_data);
    string progName = "";
    if (line_data.operation == "start")
    {
        if (line_data.has_label)
            progName = line_data.label;
        listingFile << createListingLine(line_data, "") << endl;
        //Read and parse next line
        error.line_num++;
        if (!getline(inFile, line))
        {
            error = set_err(error, "Only the start line in the file.", line, true);
            cerr << endl << to_string(error) << endl << endl;
        }
        error |= parse_line_p2(line, &line_data);
        error.line = line;
    }
    objFile.CreateHeaderRecord(progName, line_data.loc_ctr, prog_length);

    bool end_reached = false;
    bool error_occurred = error.err_flag;
    int base = -1;
    while (!error.crit_err && !end_reached)
    {
        string objCode = "";
        //Search for operation in OT
        bool f4_type = line_data.operation[0] == '+';
        string search = f4_type ? line_data.operation.substr(1) : line_data.operation; //If type 4, remove + for search
        opcode_t operation = OT::Search(search);
        if (f4_type && operation.format != 3) //If found, but not a type 4 instruction, throw error
            error |= set_err(error, search + " is not a valid format 4 instruction.", line);
        if (f4_type)
            operation.format = 4;
        //If instruction
        if (operation.format != 0)
        {
            //Parse the operand
            exp_eval exp_out;
            extrn_exp external_symbols;
            int adr;
            bool baseUsed;
            switch (operation.format)
            {
            case 2:
                //Parse Expression
                error |= format2_parse(line_data.expression, rst, &exp_out);
                adr = exp_out.value;
                break;
            case 3:
                //Parse Expression
                if (line_data.expression[0] == '=')
                    lt.AdrLookup(line_data.expression, exp_out.value);
                else
                    error |= non_literal_parse(line_data.expression, st, &exp_out, &external_symbols);
                
                //Calculate Address Field
                error |= calculateAddress(exp_out, line_data.loc_ctr + operation.format, base, f4_type, adr, baseUsed);

                //External Symbols not allowed in format 3 instruction
                if (external_symbols.extrn1)
                    error |= set_err(error, "External symbols are not allowed in a format 3 instruction.");
                break;
            case 4:
                //Parse expression
                if (line_data.expression[0] == '=')
                    lt.AdrLookup(line_data.expression, exp_out.value);
                else
                    error |= non_literal_parse(line_data.expression, st, &exp_out, &external_symbols);

                //Calculate Address Field
                error |= calculateAddress(exp_out, line_data.loc_ctr + operation.format, base, f4_type, adr, baseUsed);
                
                //Create Modification Records if External Symbols Used
                if (external_symbols.extrn1)
                    objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol1.symbol, true, true);
                if (external_symbols.extrn2)
                    objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol2.symbol, true, external_symbols.extrn2Add);
                if (!external_symbols.extrn1 && exp_out.rflag)
                    objFile.CreateModificationRecord(line_data.loc_ctr, progName, true, true);
                break;
            default:
                break;
            }

            //Assemble Instruction
            error |= assembleInstruction(operation, exp_out.adrMode, exp_out.index, baseUsed, adr, objCode);

            if (!error.err_flag)
                objFile.AppendTextRecord(objCode, line_data.loc_ctr);
            listingFile << createListingLine(line_data, objCode) << endl;
        }
        //If not instruction
        else
            error |= resolve_assembly_directive_p2(line_data, progName, objFile, listingFile, st, base);
        //End Line Processing

        //Report error if there is one.
        error_occurred |= error.err_flag;
        if (error.err_flag)
        {
            cerr << to_string(error) << endl << endl;
            error.err_flag = false;
            error.msg = "";
        }
        
        //Read next line
        if (!getline(inFile, line))
            end_reached = true;
        error |= parse_line_p2(line, &line_data);
        error.line = line;
        error.line_num = line_data.line_num;

        if (line_data.operation == "end")
        {
            end_reached = true;
            listingFile << createListingLine(line_data, "") << endl;
            //Dump Literals
            LTNode* current_node = lt.GetHead();
            while (current_node != nullptr)
            {
                line_parse_data_p2_t literal_line_data;
                literal_line_data.has_label = true; literal_line_data.label = "*"; literal_line_data.expression = "";
                literal_line_data.operation = current_node->value.literal_name;
                literal_line_data.loc_ctr = current_node->value.address;
                error.line_num++;
                literal_line_data.line_num = error.line_num;

                listingFile << createListingLine(literal_line_data, current_node->value.value) << endl;
                objFile.AppendTextRecord(current_node->value.value, current_node->value.address);
                current_node = current_node->next;
            }
            //Dump Symbol Table to Listing File
            listingFile << endl << "SYMBOL TABLE" << endl;
            st.Dump(listingFile);
            //Determine if starting address
            int first_instr_adr = -1;
            exp_eval out;
            extrn_exp external_symbols;
            if (line_data.expression != "")
            {
                error |= non_literal_parse(line_data.expression, st, &out, &external_symbols);
                first_instr_adr = out.value;
            }
            objFile.Finalize(first_instr_adr);
        }

    }

    return error_occurred;
}

/********************************************************************
*** FUNCTION resolve_assembly_directive_p2 ***
*********************************************************************
*** DESCRIPTION : Resolves an assembly directive in pass 2. ***
*** INPUT ARGS : line_parse_data_p2_t line_data - The line data
                 string prog_name - The name of the program ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : OFT& objFile - The object file handle
                  ofstream& listingFile - The listing file handle
                  ST& st - The symbol table
                  int& base - The value of the base register ***
*** RETURN : err_t ***
********************************************************************/
err_t resolve_assembly_directive_p2(line_parse_data_p2_t line_data, string prog_name, OFT& objFile, ofstream& listingFile, ST& st, int& base)
{
    err_t error;

    if (line_data.operation == "byte")
    {
        string objCode = "";
        error = literal_operand_parse(line_data.expression, objCode);
        objFile.AppendTextRecord(objCode, line_data.loc_ctr);
        listingFile << createListingLine(line_data, objCode) << endl;
    }

    else if (line_data.operation == "word")
    {
        exp_eval out;
        extrn_exp external_symbols;
        error = non_literal_parse(line_data.expression, st, &out, &external_symbols);
        
        stringstream objCode;
        objCode << setfill('0') << setw(6) << right << hex << out.value;
        objFile.AppendTextRecord(objCode.str(), line_data.loc_ctr);
        listingFile << createListingLine(line_data, objCode.str()) << endl;

        if (external_symbols.extrn1)
            objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol1.symbol, false, true);
        if (external_symbols.extrn2)
            objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol2.symbol, false, external_symbols.extrn2Add);
        if (out.rflag)
            objFile.CreateModificationRecord(line_data.loc_ctr, prog_name, false, true);
    }

    else if (line_data.operation == "base")
    {
        exp_eval out;
        extrn_exp external_symbols;
        error = non_literal_parse(line_data.expression, st, &out, &external_symbols);
        listingFile << createListingLine(line_data, "") << endl;

        base = out.value;
        if (external_symbols.extrn1)
            error = set_err(error, line_data.expression + " has an external symbol which is an allowed value for the base register.");
    }

    else if (line_data.operation == "extdef")
    {
        error = objFile.CreateDefineRecord(line_data.expression, st);
        listingFile << createListingLine(line_data, "") << endl;
    }
    
    else if (line_data.operation == "extref")
    {
        error = objFile.CreateReferenceRecord(line_data.expression, st);
        listingFile << createListingLine(line_data, "") << endl;
    }
    
    else if (line_data.operation != "resb" && line_data.operation != "resw" && line_data.operation != "equ")
    {
        error = set_err(error, line_data.operation + " is not a defined assembly directive or instruction.");
        listingFile << createListingLine(line_data, "") << endl;
    }

    return error;
}

/********************************************************************
*** FUNCTION calculateAddress ***
*********************************************************************
*** DESCRIPTION : Calculates the address for the instruction ***
*** INPUT ARGS : exp_eval expEval - The expression eval data
                 int adrNextInstr - loc_ctr + format or the address of the next instruction
                 int base - The current base value
                 bool format4 - Is it a format 4 instruction ***
*** OUTPUT ARGS : int& adr - The address calculated
                  bool& baseUsed - True if base relative was used ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t calculateAddress(exp_eval expEval, int adrNextInstr, int base, bool format4,  int& adr, bool& baseUsed)
{
    err_t error;

    baseUsed = false;
    if (expEval.adrMode == AddressMode::immediate || format4)
        adr = expEval.value;
    else
    {
        adr = expEval.value - adrNextInstr;
        if (adr < -2048 || adr > 2047)
        {
            if (base != -1)
            {
                adr = expEval.value - base;
                baseUsed = true;
                if (adr < 0 || adr > 4095)
                    error = set_err(error, "Out of range of Base and PC. Consider using format 4 instruction.");
            }
            else
                error = set_err(error, "Out of range of PC. Consider using base register.");
        }
    }

    return error;
}

/********************************************************************
*** FUNCTION assembleInstruction ***
*********************************************************************
*** DESCRIPTION : Creates the object code for an instruction ***
*** INPUT ARGS : opcode_t operation - The opcode and format of instruction
                 AddressingMode adrMode - The address mode
                 bool indexing - If indexing is used
                 bool baseUsed - If base is used otherwise assume PC-relative
                 int adr - The address field of the instruction ***
*** OUTPUT ARGS : string& objCode - The object code created ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t assembleInstruction(opcode_t operation, AddressMode adrMode, bool indexing, bool baseUsed, int adr, string& objCode)
{
    err_t error;
    stringstream objCodeMaker;
    objCodeMaker << setfill('0') << hex << right;

    if (operation.format == 1)
        objCodeMaker << setw(2) << (int)operation.opcode;
    else if (operation.format == 2)
        objCodeMaker << setw(2) << (int)operation.opcode << setw(2) << adr;
    else if (operation.format == 3)
    {
        objCodeMaker << setw(2) << operation.opcode + adrMode;
        objCodeMaker << setw(1) << (indexing * 8) + (baseUsed * 2) + (adrMode == AddressMode::immediate ? 0 : 2);
        stringstream hexConverter;
        hexConverter << setfill('0') << hex << right << adr;
        string hexVal = hexConverter.str();
        objCodeMaker << setw(3) << (hexVal.length() > 3 ? hexVal.substr(hexVal.length()-3,hexVal.length()) : hexVal);
    }
    else
    {
        objCodeMaker << setw(2) << operation.opcode + adrMode;
        objCodeMaker << setw(1) << (indexing * 8) + 1;
        stringstream hexConverter;
        hexConverter << setfill('0') << hex << right << adr;
        string hexVal = hexConverter.str();
        objCodeMaker << setw(5) << (hexVal.length() > 5 ? hexVal.substr(hexVal.length()-5,hexVal.length()) : hexVal);
    }
    objCode = objCodeMaker.str();
    return error;

}

/********************************************************************
*** FUNCTION parse_line_p2 ***
*********************************************************************
*** DESCRIPTION : Parses the given line for pass 2 information ***
*** INPUT ARGS : string line - The line to parse ***
*** OUTPUT ARGS : line_parse_data_p2_t* line_data ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t parse_line_p2(string line, line_parse_data_p2_t* line_data)
{
    line_data->line_num = stoi(line.substr(0,3)); //Get line number
    line_data->loc_ctr = stoi(line.substr(6,5),0,16); //Get loc_ctr value
    
    line_parse_data_p1_t rest_of_line;
    err_t error = parse_line_p1(line.substr(11), &rest_of_line); //Get rest of line

    line_data->comment_line = rest_of_line.comment_line;
    line_data->expression = rest_of_line.expression;
    line_data->has_label = rest_of_line.has_label;
    line_data->label = rest_of_line.label;
    line_data->operation = rest_of_line.operation;

    return error;
}

/********************************************************************
*** FUNCTION createListingLine ***
*********************************************************************
*** DESCRIPTION : Creates a listing line ***
*** INPUT ARGS : line_parse_data_p2 line_data - The line data
                 string objCode - The object code ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : NA ***
*** RETURN : string ***
********************************************************************/
string createListingLine(line_parse_data_p2_t line_data, string objCode)
{
    stringstream out;
    //Line Number and Loc_Ctr
    out << setfill('0') << right << setw(3) << line_data.line_num << " ";
    out << hex << setw(5) << line_data.loc_ctr << "   ";
    //Label
    if (line_data.has_label)
    {
        if (line_data.label.length() > 10) 
            line_data.label = line_data.label.substr(0,10);
        out << setfill(' ') << left << setw(10) << line_data.label << " ";
    }
    else
        out << setfill(' ') << left << setw(10) << " " << " ";

    //Operation
    if (line_data.operation.length() > 8) 
            line_data.operation = line_data.operation.substr(0,8);
    out << setw(8) << line_data.operation << " ";

    //Expression
    if (line_data.expression.length() > 20) 
            line_data.expression = line_data.expression.substr(0,20);
    out << setw(20) << line_data.expression << " ";
    //Object Code
    out << objCode;

    return out.str();
}