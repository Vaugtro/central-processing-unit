#include "cpu.h"

#include "opcode/opcode.h"
#include "../tui/tui.h"

#include <stdio.h>
#include <stdlib.h>

void fetch(CPU *cpu) {
    cpu->mar = cpu->pc;
    cpu->mbr = cpu->memoria[cpu->mar];
    
    
    cpu->ir  = (unsigned char)(cpu->mbr >> 3); 
    cpu->ro0 = (unsigned char)(cpu->mbr & 0x07);
    
    cpu->pc++;
}

void decode(CPU *cpu) {
    // Sem operandos extras (ro0 já foi pego no fetch para o OP_NOT)
    if (cpu->ir == OP_HLT || cpu->ir == OP_NOP || cpu->ir == OP_NOT) {
        return;
    }

    // Instruções com 2 registradores (ex: ADD r0, r1)
    // ro0 já foi extraído, então só precisamos ler 1 byte para o ro1
    if (cpu->ir >= OP_LDR && cpu->ir <= OP_XOR) {
        cpu->mar = cpu->pc;
        cpu->mbr = cpu->memoria[cpu->mar];
        cpu->ro1 = (unsigned char)(cpu->mbr & 0x07);
        cpu->pc++;
        return;
    }

    // Instruções de salto (ex: JMP imm)
    // Só precisamos ler os 2 bytes do imediato
    if (cpu->ir >= OP_JE && cpu->ir <= OP_JMP) {
        cpu->mar = cpu->pc;
        cpu->mbr = cpu->memoria[cpu->mar];
        cpu->imm = (unsigned short int)(cpu->mbr << 8);
        cpu->pc++;
        
        cpu->mar = cpu->pc;
        cpu->mbr = cpu->memoria[cpu->mar];
        cpu->imm |= (unsigned short int)(cpu->mbr & 0xFF);
        cpu->pc++;
        return;
    }

    // Instruções com registrador e imediato (ex: LD r0, imm)
    // ro0 já foi extraído, então só precisamos ler os 2 bytes do imediato
    if (cpu->ir >= OP_LD && cpu->ir <= OP_RSH) {
        cpu->mar = cpu->pc;
        cpu->mbr = cpu->memoria[cpu->mar];
        cpu->imm = (unsigned short int)(cpu->mbr << 8);
        cpu->pc++;
        
        cpu->mar = cpu->pc;
        cpu->mbr = cpu->memoria[cpu->mar];
        cpu->imm |= (unsigned short int)(cpu->mbr & 0xFF);
        cpu->pc++;
        return;
    }
}

void execute(CPU *cpu) {
    cpu->ciclos++;
    
    switch (cpu->ir) {
        case OP_HLT:  exec_hlt(cpu);  break;
        case OP_NOP:  exec_nop(cpu);  break;
        case OP_LDR:  exec_ldr(cpu);  break;
        case OP_STR:  exec_str(cpu);  break;
        case OP_ADD:  exec_add(cpu);  break;
        case OP_SUB:  exec_sub(cpu);  break;
        case OP_MUL:  exec_mul(cpu);  break;
        case OP_DIV:  exec_div(cpu);  break;
        case OP_CMP:  exec_cmp(cpu);  break;
        case OP_MOVR: exec_movr(cpu); break;
        case OP_AND:  exec_and(cpu);  break;
        case OP_OR:   exec_or(cpu);   break;
        case OP_XOR:  exec_xor(cpu);  break;
        case OP_NOT:  exec_not(cpu);  break;
        case OP_JE:   exec_je(cpu);   break;
        case OP_JNE:  exec_jne(cpu);  break;
        case OP_JL:   exec_jl(cpu);   break;
        case OP_JLE:  exec_jle(cpu);  break;
        case OP_JG:   exec_jg(cpu);   break;
        case OP_JGE:  exec_jge(cpu);  break;
        case OP_JMP:  exec_jmp(cpu);  break;
        case OP_LD:   exec_ld(cpu);   break;
        case OP_ST:   exec_st(cpu);   break;
        case OP_MOVI: exec_movi(cpu); break;
        case OP_ADDI: exec_addi(cpu); break;
        case OP_SUBI: exec_subi(cpu); break;
        case OP_MULI: exec_muli(cpu); break;
        case OP_DIVI: exec_divi(cpu); break;
        case OP_LSH:  exec_lsh(cpu);  break;
        case OP_RSH:  exec_rsh(cpu);  break;
        default: 
            fprintf(stderr, "\n[EXCEPTION] Falha de Hardware (Illegal Instruction)!\n");
            fprintf(stderr, "Opcode desconhecido: 0x%02X no endereco: 0x%04X\n", cpu->ir, cpu->pc - 1);
            
            exit(EXIT_FAILURE);
    }
}