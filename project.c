#include "spimcore.h"

/* ALU */
/* 10 Points */
void ALU(unsigned A, unsigned B, char ALUControl, unsigned* ALUresult,
         char* Zero)
{
    // Implement the operations on input parameters A and B according to
    // ALUControl.

    // 000(0) = Z = A+B
    if (ALUControl == 0) {
        *ALUresult = A + B;
    }
    // 001(1) = Z = A-B
    if (ALUControl == 1) {
        *ALUresult = A - B;
    }

    // 010(2) = if A < B, Z = 1; otherwise, Z = 0
    if (ALUControl == 2) {
        // Make A & B signed
        if ((int)A < (int)B) {
            *ALUresult = 1;
        }
        else {
            *ALUresult = 0;
        }
    }
    // 011(3) = if A < B, Z = 1;
    // otherwise, Z = 0 (A and B are unsigned integers)
    if (ALUControl == 3) {
        // Unsigned version of 2
        if (A < B) {
            *ALUresult = 1;
        }
        else {
            *ALUresult = 0;
        }
    }

    // 100(4) = Z = A AND B
    if (ALUControl == 4) {
        *ALUresult = A & B;
    }
    // 101(5) = Z = A OR B
    if (ALUControl == 5) {
        *ALUresult = A | B;
    }

    // 110(6) = Z = Shift B left by 16 bits
    if (ALUControl == 6) {
        *ALUresult = B << 16;
    }
    // 111(7) = Z = NOT A
    if (ALUControl == 7) {
        *ALUresult = ~A;
    }

    // Assign Zero to 1 if the result is zero;
    // otherwise, assign 0.

    if (*ALUresult == 0) {
        *Zero = 1;
    }
    else {
        *Zero = 0;
    }
}

/* instruction fetch */
/* 10 Points */
int instruction_fetch(unsigned PC, unsigned* Mem, unsigned* instruction) 
{
    if (PC % 4 != 0 || PC > 0xFFFF)
        return 1;

    
    *instruction = Mem[PC >> 2];
    return 0;
}

/* instruction partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned* op, unsigned* r1,
                           unsigned* r2, unsigned* r3, unsigned* funct,
                           unsigned* offset, unsigned* jsec)
{
// Shift each field down and mask off its bits
    *op     = (instruction >> 26) & 0x3F;
    *r1     = (instruction >> 21) & 0x1F;
    *r2     = (instruction >> 16) & 0x1F;
    *r3     = (instruction >> 11) & 0x1F;
    *funct  = instruction & 0x3F;
    *offset = instruction & 0xFFFF;
    *jsec   = instruction & 0x3FFFFFF;
}

/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op,struct_controls *controls)
{
    // Reset all signals then set only what each instruction needs
    controls->RegDst   = 0;
    controls->Jump     = 0;
    controls->Branch   = 0;
    controls->MemRead  = 0;
    controls->MemtoReg = 0;
    controls->ALUOp    = 0;
    controls->MemWrite = 0;
    controls->ALUSrc   = 0;
    controls->RegWrite = 0;
    // 2 = don't care
    switch (op)
    {
        case 0x00: // R-type, ALU uses funct
            controls->RegDst   = 1;
            controls->ALUOp    = 7;
            controls->RegWrite = 1;
            break;
        case 0x08: // addi
            controls->ALUSrc   = 1;
            controls->RegWrite = 1;
            break;
        case 0x23: // lw
            controls->MemRead  = 1;
            controls->MemtoReg = 1;
            controls->ALUSrc   = 1;
            controls->RegWrite = 1;
            break;
        case 0x2B: // sw
            controls->RegDst   = 2;
            controls->MemtoReg = 2;
            controls->MemWrite = 1;
            controls->ALUSrc   = 1;
            break;
        case 0x0F: // lui, shift left 16
            controls->ALUOp    = 6;
            controls->ALUSrc   = 1;
            controls->RegWrite = 1;
            break;
        case 0x04: // beq, subtract to compare
            controls->RegDst   = 2;
            controls->Branch   = 1;
            controls->MemtoReg = 2;
            controls->ALUOp    = 1;
            break;
        case 0x0A: // slti
            controls->ALUOp    = 2;
            controls->ALUSrc   = 1;
            controls->RegWrite = 1;
            break;
        case 0x0B: // sltiu
            controls->ALUOp    = 3;
            controls->ALUSrc   = 1;
            controls->RegWrite = 1;
            break;
        case 0x02: // j
            controls->RegDst   = 2;
            controls->Jump     = 1;
            controls->MemtoReg = 2;
            controls->ALUSrc   = 2;
            break;

        default:
            return 1;
    }
    return 0;
}

/* Read Register */
/* 5 Points */
void read_register(unsigned r1, unsigned r2, unsigned* Reg, unsigned* data1,
                   unsigned* data2){
    //read the registers addressed by r1 and r2 from Reg, and write the read values
    //to data1 and data2 respectively.
    *data1 = Reg[r1]; 

    *data2 = Reg[r2];
}

/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset, unsigned* extended_value) {
    //(left)8 | 8(right)
    if (offset & 0x8000){ //check if leftmost bit is neg(1)
        *extended_value = offset | 0xFFFF0000; //make upper 16 bits 1s
    }
    else{//leftmost bit is pos(0)
        *extended_value = offset; //make upper 16 bits 0s
    }
}

/* ALU operations */
/* 10 Points */
int ALU_operations(unsigned data1, unsigned data2, unsigned extended_value,
                   unsigned funct, char ALUOp, char ALUSrc, unsigned* ALUresult,
                   char* Zero)
{
    if (ALUOp == 0) {//The ALU does addition
        if (ALUSrc == 0) {//use data2
            ALU(data1, data2, 0, ALUresult, Zero);
        }
        else {//use extended_value
            ALU(data1, extended_value, 0, ALUresult, Zero);
        }
    }
    else if (ALUOp == 1) {//ALU does subtraction
        if (ALUSrc == 0) {//use data2
            ALU(data1, data2, 1, ALUresult, Zero);
        }
        else {//use extended_value
            ALU(data1, extended_value, 1, ALUresult, Zero);
        }
    }
    else if (ALUOp == 7) {//R-Type instructions, check funct to figure out which to use
        if (funct == 0x20) {//Add
            ALU(data1, data2, 0, ALUresult, Zero);
        }
        else if (funct == 0x22) {//Sub
            ALU(data1, data2, 1, ALUresult, Zero);
        }
        else if (funct == 0x2A) {//Slt, signed comp
            ALU(data1, data2, 2, ALUresult, Zero);
        }
        else if (funct == 0x2B) {//sltu, unsigned comp
            ALU(data1, data2, 3, ALUresult, Zero);
        }
        else if (funct == 0x24) {//and
            ALU(data1, data2, 4, ALUresult, Zero);
        }
        else if (funct == 0x25) {//or
            ALU(data1, data2, 5, ALUresult, Zero);
        }
        else {//if none of the funct values match
            return 1; 
        }
    }
    else if (ALUOp == 6) {//shift left by 16 bits 
        ALU(data1, extended_value, 6, ALUresult, Zero);
    }
             else if (ALUOp >= 2 && ALUOp <= 5) {
    // Select the second ALU operand
    if (ALUSrc == 1) {
        ALU(data1, extended_value, ALUOp, ALUresult, Zero);
    }
    else {
        ALU(data1, data2, ALUOp, ALUresult, Zero);
    }
}
    else {//if ALUOp value wasn't recognised
        return 1;
    }
    //If all values were recognised; function was successful
    return 0;
}
    /* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult, unsigned data2, char MemWrite,
              char MemRead, unsigned* memdata, unsigned* Mem)
{
    // Check if a memory operation is enabled
    if (MemRead == 1 || MemWrite == 1)
    {
        // Halt if the address is misaligned or out of bounds
        if (ALUresult % 4 != 0 || ALUresult > 0xFFFF)
        {
            return 1;
        }

        // Read data from memory
        if (MemRead == 1)
        {
            *memdata = Mem[ALUresult >> 2];
        }

        // Write data to memory
        if (MemWrite == 1)
        {
            Mem[ALUresult >> 2] = data2;
        }
    }

    // No halt condition occurred
    return 0;
}


/* Write Register */
/* 10 Points */
void write_register(unsigned r2, unsigned r3, unsigned memdata,
                    unsigned ALUresult, char RegWrite, char RegDst,
                    char MemtoReg, unsigned* Reg)
{
    unsigned destination;
    unsigned value;

    // Check if register writing is enabled
    if (RegWrite == 1)
    {
        // Select the destination register
        if (RegDst == 1)
        {
            destination = r3;
        }
        else
        {
            destination = r2;
        }

        // Select the data source
        if (MemtoReg == 1)
        {
            value = memdata;
        }
        else
        {
            value = ALUresult;
        }

        // Preserve the zero register
        if (destination != 0)
        {
            Reg[destination] = value;
        }
    }
}


/* PC update */
/* 10 Points */
void PC_update(unsigned jsec, unsigned extended_value, char Branch,
               char Jump, char Zero, unsigned* PC)
{
    // Advance to the next instruction
    *PC = *PC + 4;

    // Update PC if the branch is taken
    if (Branch == 1 && Zero == 1)
    {
        *PC = *PC + (extended_value << 2);
    }

    // Update PC for a jump instruction
    if (Jump == 1)
    {
        *PC = (*PC & 0xF0000000) | (jsec << 2);
    }
}
