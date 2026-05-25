#ifndef OPCODES_H
#define OPCODES_H

#define OP_HLT  0x00
#define OP_NOP  0x01
#define OP_LDR  0x02
#define OP_STR  0x03
#define OP_ADD  0x04
#define OP_SUB  0x05
#define OP_MUL  0x06
#define OP_DIV  0x07
#define OP_CMP  0x08
#define OP_MOVR 0x09
#define OP_AND  0x0A
#define OP_OR   0x0B
#define OP_XOR  0x0C
#define OP_NOT  0x0D
#define OP_JE   0x0E
#define OP_JNE  0x0F
#define OP_JL   0x10
#define OP_JLE  0x11
#define OP_JG   0x12
#define OP_JGE  0x13
#define OP_JMP  0x14
#define OP_LD   0x15
#define OP_ST   0x16
#define OP_MOVI 0x17
#define OP_ADDI 0x18
#define OP_SUBI 0x19
#define OP_MULI 0x1A
#define OP_DIVI 0x1B
#define OP_LSH  0x1C
#define OP_RSH  0x1D

#endif /* OPCODES_H */