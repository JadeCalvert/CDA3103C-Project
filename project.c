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
int instruction_fetch(unsigned PC, unsigned* Mem, unsigned* instruction) {}

/* instruction partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned* op, unsigned* r1,
                           unsigned* r2, unsigned* r3, unsigned* funct,
                           unsigned* offset, unsigned* jsec)
{
}

/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op, struct_controls* controls) {}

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
        *extended_value = offset | 0xFFFFF0000; //make upper 16 bits 1s
    }
    else{//leftmost bit is pos(0)
        *extended_value = offset | 0x0000FFFF; //make upper 16 bits 0s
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
    else if (ALUOp == 2) {//R-Type instructions, check funct to figure out which to use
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
    else if (ALUOp == 3) {//shift left by 16 bits (places value in upper 16 bits)
        ALU(data1, extended_value, 6, ALUresult, Zero);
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
                  char MemRead, unsigned* memdata, unsigned* Mem){
    }

    /* Write Register */
    /* 10 Points */
    void write_register(unsigned r2, unsigned r3, unsigned memdata,
                        unsigned ALUresult, char RegWrite, char RegDst,
                        char MemtoReg, unsigned* Reg)
    {
    }

    /* PC update */
    /* 10 Points */
    void PC_update(unsigned jsec, unsigned extended_value, char Branch,
                   char Jump, char Zero, unsigned* PC)
    {
    }
