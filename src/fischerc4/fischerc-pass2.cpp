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

/********************************************************************
*** FUNCTION resolve_assembly_directive_p2 ***
*********************************************************************
*** DESCRIPTION : Resolves an assembly directive in pass 2. ***
*** INPUT ARGS : line_parse_data_p2_t line_data - The line data ***
*** OUTPUT ARGS : NA ***
*** IN/OUT ARGS : OFT& objFile - The object file handle
                  ofstream& listingFile - The listing file handle
                  ST& st - The symbol table
                  int& base - The value of the base register ***
*** RETURN : err_t ***
********************************************************************/
err_t resolve_assembly_directive_p2(line_parse_data_p2_t line_data, OFT& objFile, ofstream& listingFile, ST& st, int& base)
{
    err_t error;

    if (line_data.operation == "byte")
    {
        string objCode = "";
        error = literal_operand_parse(line_data.expression, objCode);
        objFile.AppendTextRecord(objCode, line_data.loc_ctr);
    }

    else if (line_data.operation == "word")
    {
        exp_eval out;
        extrn_exp external_symbols;
        error = non_literal_parse(line_data.expression, st, &out, &external_symbols);
        
        stringstream objCode;
        objCode << setfill('0') << setw(6) << right << hex << out.value;
        objFile.AppendTextRecord(objCode.str(), line_data.loc_ctr);

        if (external_symbols.extrn1)
            objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol1.symbol, false, true);
        if (external_symbols.extrn2)
            objFile.CreateModificationRecord(line_data.loc_ctr, external_symbols.extrnSymbol2.symbol, false, external_symbols.extrn2Add);
    }

    else if (line_data.operation == "base")
    {
        exp_eval out;
        extrn_exp external_symbols;
        error = non_literal_parse(line_data.expression, st, &out, &external_symbols);

        base = out.value;
        if (external_symbols.extrn1)
            error = set_err(error, line_data.expression + " has an external symbol which is an allowed value for the base register.");
    }

    else if (line_data.operation == "extdef")
        error = objFile.CreateDefineRecord(line_data.expression, st);
    
    else if (line_data.operation == "extref")
        error = objFile.CreateReferenceRecord(line_data.expression, st);
    
    else if (line_data.operation != "resb" && line_data.operation != "resw" && line_data.operation != "equ")
        error = set_err(error, line_data.operation + " is not a defined assembly directive or instruction.");

    return error;
}

/********************************************************************
*** FUNCTION calculateAddress ***
*********************************************************************
*** DESCRIPTION : Calculates the address for the instruction ***
*** INPUT ARGS : exp_eval expEval - The expression eval data
                 int adrNextInstr - loc_ctr + format or the address of the next instruction
                 int base - The current base value ***
*** OUTPUT ARGS : int& adr - The address calculated
                  bool& baseUsed - True if base relative was used ***
*** IN/OUT ARGS : NA ***
*** RETURN : err_t ***
********************************************************************/
err_t calculateAddress(exp_eval expEval, int adrNextInstr, int base, int& adr, bool& baseUsed)
{
    err_t error;

    baseUsed = false;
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
        objCodeMaker << setw(2) << operation.opcode;
    else if (operation.format == 2)
        objCodeMaker << setw(2) << operation.opcode << setw(2) << adr;
    else if (operation.format == 3)
    {
        objCodeMaker << setw(2) << (operation.opcode << 2) + adrMode;
        objCodeMaker << setw(1) << (indexing * 8) + (baseUsed * 2) + 2;
        objCodeMaker << setw(3) << adr;
    }
    else
    {
        objCodeMaker << setw(2) << (operation.opcode << 2) + adrMode;
        objCodeMaker << setw(1) << (indexing * 8) + 1;
        objCodeMaker << setw(5) << adr;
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
    parse_integer_operand(line.substr(0,3), line_data->line_num); //Get line number
    parse_integer_operand(line.substr(6,5), line_data->loc_ctr); //Get loc_ctr value
    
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