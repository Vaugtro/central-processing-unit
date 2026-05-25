#ifndef CPU_H
#define CPU_H

typedef struct {
    unsigned char      memoria[256];
    unsigned int       mbr;
    unsigned short int mar;
    unsigned char      ir, ro0, ro1;
    unsigned short int imm, pc;
    unsigned char      e, l, g;
    unsigned short int reg[8];
    int                rodando; // Flag para controle do loop principal - NÃO É UM REGISTRADOR REAL, APENAS UMA FLAG
    int                ciclos; // Contador de ciclos para análise de desempenho - NÃO É UM REGISTRADOR REAL, APENAS UMA MÉTRICA
} CPU;

void fetch(CPU *cpu);
void decode(CPU *cpu);
void execute(CPU *cpu);

#endif /* CPU_H */