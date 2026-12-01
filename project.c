#include "spimcore.h"

/* ALU */
/* 10 Points */
void ALU(unsigned A, unsigned B, char ALUControl, unsigned* ALUresult,
         char* Zero) {

            //Implement the operations on input parameters A and B according to
            //ALUControl.

            //000(0) = Z = A+B
            if(ALUControl == 0){
                *ALUresult = A + B;

            }
            //001(1) = Z = A-B
            if(ALUControl == 1){
                *ALUresult = A - B;

            }

            //010(2) = if A < B, Z = 1; otherwise, Z = 0
            if(ALUControl == 2){
                //Make A & B signed
                if((int)A < (int)B){
                    *ALUresult = 1;
                }
                else{
                    *ALUresult = 0;
                }
            }
            //011(3) = if A < B, Z = 1; 
            //otherwise, Z = 0 (A and B are unsigned integers)
            if(ALUControl == 3){
                //Unsigned version of 2
                if(A < B){
                    *ALUresult = 1;
                }
                else{
                    *ALUresult = 0;
                }      

            }

            //100(4) = Z = A AND B
            if(ALUControl == 4){
                *ALUresult = A & B;

            }
            //101(5) = Z = A OR B
            if(ALUControl == 5){
                *ALUresult = A | B;

            }

            //110(6) = Z = Shift B left by 16 bits
            if(ALUControl == 6){
                *ALUresult = B << 16;

            }
            //111(7) = Z = NOT A
            if(ALUControl == 7){
                *ALUresult = ~A;

            }

            //Assign Zero to 1 if the result is zero; 
            //otherwise, assign 0.

            if(*ALUresult == 0){
                *Zero = 1;
            }
            else{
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
                           unsigned* offset, unsigned* jsec) {}

/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op, struct_controls* controls) {}

/* Read Register */
/* 5 Points */
void read_register(unsigned r1, unsigned r2, unsigned* Reg, unsigned* data1,
                   unsigned* data2) {}

/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset, unsigned* extended_value) {}

/* ALU operations */
/* 10 Points */
int ALU_operations(unsigned data1, unsigned data2, unsigned extended_value,
                   unsigned funct, char ALUOp, char ALUSrc, unsigned* ALUresult,
                   char* Zero) {
                    //1. Call the ALU function
                    ALU(data1, data2, ALUSrc, ALUresult, Zero);

                    //perform the operations on data1 and data 2 or 
                    //extended_value (determined by ALUsrc)

                    //two possible combinations  data1 and 2 or datat1 and extended value
                    //data1 (A), but B can be either data2 or extended value

                    //The ALU operation performed is based on ALUOp and funct.


                   //The result of the operation should be written to ALUresult and Zero
                   //should be updated as a result of calling ALU(…)

                    //Return 1 if a halt condition occurs; 
                    //otherwise, return 0.
                   }

/* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult, unsigned data2, char MemWrite, char MemRead,
              unsigned* memdata, unsigned* Mem) {}

/* Write Register */
/* 10 Points */
void write_register(unsigned r2, unsigned r3, unsigned memdata,
                    unsigned ALUresult, char RegWrite, char RegDst,
                    char MemtoReg, unsigned* Reg) {}

/* PC update */
/* 10 Points */
void PC_update(unsigned jsec, unsigned extended_value, char Branch, char Jump,
               char Zero, unsigned* PC) {}
