#include "reader.h"

int get_opcode(const char *mnemonic) {
    if (strcmp(mnemonic, "hlt")  == 0) return OP_HLT;
    if (strcmp(mnemonic, "nop")  == 0) return OP_NOP;
    if (strcmp(mnemonic, "ldr")  == 0) return OP_LDR;
    if (strcmp(mnemonic, "str")  == 0) return OP_STR;
    if (strcmp(mnemonic, "add")  == 0) return OP_ADD;
    if (strcmp(mnemonic, "sub")  == 0) return OP_SUB;
    if (strcmp(mnemonic, "mul")  == 0) return OP_MUL;
    if (strcmp(mnemonic, "div")  == 0) return OP_DIV;
    if (strcmp(mnemonic, "cmp")  == 0) return OP_CMP;
    if (strcmp(mnemonic, "movr") == 0) return OP_MOVR;
    if (strcmp(mnemonic, "and")  == 0) return OP_AND;
    if (strcmp(mnemonic, "or")   == 0) return OP_OR;
    if (strcmp(mnemonic, "xor")  == 0) return OP_XOR;
    if (strcmp(mnemonic, "not")  == 0) return OP_NOT;
    if (strcmp(mnemonic, "je")   == 0) return OP_JE;
    if (strcmp(mnemonic, "jne")  == 0) return OP_JNE;
    if (strcmp(mnemonic, "jl")   == 0) return OP_JL;
    if (strcmp(mnemonic, "jle")  == 0) return OP_JLE;
    if (strcmp(mnemonic, "jg")   == 0) return OP_JG;
    if (strcmp(mnemonic, "jge")  == 0) return OP_JGE;
    if (strcmp(mnemonic, "jmp")  == 0) return OP_JMP;
    if (strcmp(mnemonic, "ld")   == 0) return OP_LD;
    if (strcmp(mnemonic, "st")   == 0) return OP_ST;
    if (strcmp(mnemonic, "movi") == 0) return OP_MOVI;
    if (strcmp(mnemonic, "addi") == 0) return OP_ADDI;
    if (strcmp(mnemonic, "subi") == 0) return OP_SUBI;
    if (strcmp(mnemonic, "muli") == 0) return OP_MULI;
    if (strcmp(mnemonic, "divi") == 0) return OP_DIVI;
    if (strcmp(mnemonic, "lsh")  == 0) return OP_LSH;
    if (strcmp(mnemonic, "rsh")  == 0) return OP_RSH;
    return -1;
}

void load_program(CPU *cpu, const char *program_name) {
    FILE *f = fopen(program_name, "r");
    if (!f) {
        printf("Erro ao abrir arquivo: %s\n", program_name);
        exit(1);
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), f)) {
        if (linha[0] == '#' || linha[0] == '\n' || linha[0] == '\r') continue;

        unsigned int addr;
        char tipo;
        char conteudo[100];

        if (sscanf(linha, "%x;%c;%[^\n\r]", &addr, &tipo, conteudo) != 3) continue;

        if (tipo == 'd') {
            unsigned int val = 0;
            sscanf(conteudo, "%x", &val);
            cpu->memoria[addr]     = (unsigned char)((val >> 8) & 0xFF);
            cpu->memoria[addr + 1] = (unsigned char)(val & 0xFF);

        } else if (tipo == 'i') {
            char mnemonic[16] = {0};
            char args[64]      = {0};

            // Lê o mnemônico e o resto da linha de forma segura
            sscanf(conteudo, "%15s %[^\n]", mnemonic, args);

            int opcode = get_opcode(mnemonic);
            if (opcode < 0) continue; // Ignora se não achou opcode

            // FORMATO 1: Sem operandos (1 byte)
            if (opcode == OP_HLT || opcode == OP_NOP) {
                cpu->memoria[addr] = (unsigned char)(opcode << 3);
            }
            // FORMATO 2: Apenas R0 (1 byte)
            else if (opcode == OP_NOT) {
                int r0 = 0;
                sscanf(args, "r%d", &r0);
                cpu->memoria[addr] = (unsigned char)((opcode << 3) | (r0 & 0x07));
            }
            // FORMATO 3: R0 e R1 (2 bytes)
            else if (opcode >= OP_LDR && opcode <= OP_XOR) {
                int r0 = 0, r1 = 0;
                sscanf(args, "r%d, r%d", &r0, &r1);
                cpu->memoria[addr]     = (unsigned char)((opcode << 3) | (r0 & 0x07));
                cpu->memoria[addr + 1] = (unsigned char)(r1 & 0x07);
            }
            // FORMATO 4: Jumps - Sem R0, apenas Endereço/Imediato (3 bytes)
            else if (opcode >= OP_JE && opcode <= OP_JMP) {
                unsigned int imm_val = 0;
                sscanf(args, "%x", &imm_val);
                cpu->memoria[addr]     = (unsigned char)(opcode << 3);
                cpu->memoria[addr + 1] = (unsigned char)((imm_val >> 8) & 0xFF);
                cpu->memoria[addr + 2] = (unsigned char)(imm_val & 0xFF);
            }
            // FORMATO 5: R0 e Endereço/Imediato (3 bytes)
            else if (opcode >= OP_LD && opcode <= OP_RSH) {
                int r0 = 0;
                unsigned int imm_val = 0;
                sscanf(args, "r%d, %x", &r0, &imm_val);
                cpu->memoria[addr]     = (unsigned char)((opcode << 3) | (r0 & 0x07));
                cpu->memoria[addr + 1] = (unsigned char)((imm_val >> 8) & 0xFF);
                cpu->memoria[addr + 2] = (unsigned char)(imm_val & 0xFF);
            }
        }
    }
    fclose(f);
}