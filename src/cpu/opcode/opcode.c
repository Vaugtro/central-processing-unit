#include "opcode.h"

#include <stdio.h>
#include <stdlib.h>

void exec_hlt(CPU *cpu) {
    cpu->rodando = 0;
}

void exec_nop(CPU *cpu) {
    // Não faz nada
}

void exec_ldr(CPU *cpu) {
    cpu->mar = cpu->reg[cpu->ro1];
    cpu->mbr = cpu->memoria[cpu->mar];
    cpu->reg[cpu->ro0] = (unsigned short int)(cpu->mbr << 8);
    cpu->mar = cpu->reg[cpu->ro1] + 1;
    cpu->mbr = cpu->memoria[cpu->mar];
    cpu->reg[cpu->ro0] |= (unsigned short int)(cpu->mbr & 0xFF);
}

void exec_str(CPU *cpu) {
    cpu->mar = cpu->reg[cpu->ro1];
    cpu->mbr = (cpu->reg[cpu->ro0] >> 8) & 0xFF;
    cpu->memoria[cpu->mar] = (unsigned char)cpu->mbr;
    cpu->mar = cpu->reg[cpu->ro1] + 1;
    cpu->mbr = cpu->reg[cpu->ro0] & 0xFF;
    cpu->memoria[cpu->mar] = (unsigned char)cpu->mbr;
}

void exec_add(CPU *cpu) {
    cpu->reg[cpu->ro0] += cpu->reg[cpu->ro1];
}

void exec_sub(CPU *cpu) {
    cpu->reg[cpu->ro0] -= cpu->reg[cpu->ro1];
}

void exec_mul(CPU *cpu) {
    cpu->reg[cpu->ro0] *= cpu->reg[cpu->ro1];
}

void exec_div(CPU *cpu) {
    if (cpu->reg[cpu->ro1] != 0) {
        cpu->reg[cpu->ro0] /= cpu->reg[cpu->ro1];
    }
}

void exec_cmp(CPU *cpu) {
    cpu->e = (cpu->reg[cpu->ro0] == cpu->reg[cpu->ro1]) ? 1 : 0;
    cpu->l = (cpu->reg[cpu->ro0] <  cpu->reg[cpu->ro1]) ? 1 : 0;
    cpu->g = (cpu->reg[cpu->ro0] >  cpu->reg[cpu->ro1]) ? 1 : 0;
}

void exec_movr(CPU *cpu) {
    cpu->reg[cpu->ro0] = cpu->reg[cpu->ro1];
}

void exec_and(CPU *cpu) {
    cpu->reg[cpu->ro0] &= cpu->reg[cpu->ro1];
}

void exec_or(CPU *cpu) {
    cpu->reg[cpu->ro0] |= cpu->reg[cpu->ro1];
}

void exec_xor(CPU *cpu) {
    cpu->reg[cpu->ro0] ^= cpu->reg[cpu->ro1];
}

void exec_not(CPU *cpu) {
    cpu->reg[cpu->ro0] = ~cpu->reg[cpu->ro0];
}

void exec_je(CPU *cpu) {
    if (cpu->e) cpu->pc = cpu->imm;
}

void exec_jne(CPU *cpu) {
    if (!cpu->e) cpu->pc = cpu->imm;
}

void exec_jl(CPU *cpu) {
    if (cpu->l) cpu->pc = cpu->imm;
}

void exec_jle(CPU *cpu) {
    if (cpu->l || cpu->e) cpu->pc = cpu->imm;
}

void exec_jg(CPU *cpu) {
    if (cpu->g) cpu->pc = cpu->imm;
}

void exec_jge(CPU *cpu) {
    if (cpu->g || cpu->e) cpu->pc = cpu->imm;
}

void exec_jmp(CPU *cpu) {
    cpu->pc = cpu->imm;
}

void exec_ld(CPU *cpu) {

    if (cpu->imm >= 255 || cpu->ro0 > 7) {
        printf("\n[ERRO CRÍTICO] Falha de Segmentação Evitada em 'ld'!\n");
        printf(" -> cpu->imm vale: %04X (decimal: %d)\n", cpu->imm, cpu->imm);
        printf(" -> cpu->ro0 vale: %d\n", cpu->ro0);
        exit(1); 
    }

    cpu->mar = cpu->imm;
    cpu->mbr = cpu->memoria[cpu->mar];
    cpu->reg[cpu->ro0] = (unsigned short int)(cpu->mbr << 8);
    cpu->mar = cpu->imm + 1;
    cpu->mbr = cpu->memoria[cpu->mar];
    cpu->reg[cpu->ro0] |= (unsigned short int)(cpu->mbr & 0xFF);
}

void exec_st(CPU *cpu) {
    cpu->mar = cpu->imm;
    cpu->mbr = (cpu->reg[cpu->ro0] >> 8) & 0xFF;
    cpu->memoria[cpu->mar] = (unsigned char)cpu->mbr;
    cpu->mar = cpu->imm + 1;
    cpu->mbr = cpu->reg[cpu->ro0] & 0xFF;
    cpu->memoria[cpu->mar] = (unsigned char)cpu->mbr;
}

void exec_movi(CPU *cpu) {
    cpu->reg[cpu->ro0] = cpu->imm;
}

void exec_addi(CPU *cpu) {
    cpu->reg[cpu->ro0] += cpu->imm;
}

void exec_subi(CPU *cpu) {
    cpu->reg[cpu->ro0] -= cpu->imm;
}

void exec_muli(CPU *cpu) {
    cpu->reg[cpu->ro0] *= cpu->imm;
}

void exec_divi(CPU *cpu) {
    if (cpu->imm != 0) {
        cpu->reg[cpu->ro0] /= cpu->imm;
    }
}

void exec_lsh(CPU *cpu) {
    cpu->reg[cpu->ro0] <<= cpu->imm;
}

void exec_rsh(CPU *cpu) {
    cpu->reg[cpu->ro0] >>= cpu->imm;
}