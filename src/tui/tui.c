#include "tui.h"
#include  "../cpu/opcode/opcode.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void clear_screen() {
    #if defined(_WIN32) || defined(_WIN64)
        // Se for Windows, usa o comando nativo do sistema
        system("cls");
    #else
        // Se for Linux ou macOS, usa o comando clear
        system("clear");
    #endif
}

void print_header() {
    printf("%s%s", CLEAR_SCREEN, CURSOR_HOME);
    printf("%s┌──────────────────────────────────────────────────────────────┐%s\n", C_TITLE, C_RST);
    printf("%s│ SIMULADOR VON NEUMANN - TUI                                  │%s\n", C_TITLE, C_RST);
    printf("%s└──────────────────────────────────────────────────────────────┘%s\n", C_TITLE, C_RST);
} 

void show_state(CPU *cpu, int delay_ms) {
    print_header();

    // 1. REGISTRADORES
    printf("\n %s■ REGISTRADORES%s\n", C_SEC, C_RST);
    printf("   ");
    for(int i = 0; i < 8; i++) {
        printf("%sR%d: %s%04X%s   ", C_RLBL, i, C_RVAL, cpu->reg[i], C_RST);
        if (i == 3) printf("\n   ");
    }
    printf("\n");

    // 2. CONTROLE & STATUS
    printf("\n %s■ UNIDADE DE CONTROLE & STATUS - %sCiclos: %04d%s\n", C_SEC, C_ACC, cpu->ciclos, C_RST);
    printf("   %sPC : %s%04X%s      %sIR : %s%02X%s      %sMBR: %s%08X%s\n", 
            C_CLBL, C_CVAL, cpu->pc, C_RST,
            C_CLBL, C_CVAL, cpu->ir, C_RST,
            C_CLBL, C_CVAL, cpu->mbr, C_RST);
            
    printf("   %sMAR: %s%04X%s      %sIMM: %s%04X%s      %sRO0: %s%X%s      %sRO1: %s%X%s\n",
            C_CLBL, C_CVAL, cpu->mar, C_RST,
            C_CLBL, C_CVAL, cpu->imm, C_RST,
            C_CLBL, C_CVAL, cpu->ro0, C_RST,
            C_CLBL, C_CVAL, cpu->ro1, C_RST);
    
    printf("   %sFLAGS »%s  Equal: %s%d%s   Lower: %s%d%s   Greater: %s%d%s\n",
            C_CLBL, C_RST,
            cpu->e ? C_ON : C_OFF, cpu->e, C_RST,
            cpu->l ? C_ON : C_OFF, cpu->l, C_RST,
            cpu->g ? C_ON : C_OFF, cpu->g, C_RST);

    // ---------------------------------------------------------
    // LÓGICA DE TAMANHO DA INSTRUÇÃO (Para o Highlighting Branco)
    // ---------------------------------------------------------
    int inst_len = 0;
    if (cpu->rodando) {
        unsigned char next_op = cpu->memoria[cpu->pc] >> 3;
        if (next_op == OP_HLT || next_op == OP_NOP || next_op == OP_NOT) {
            inst_len = 1; 
        } else if (next_op >= OP_LDR && next_op <= OP_XOR) {
            inst_len = 2; 
        } else {
            inst_len = 3; 
        }
    }

    // ---------------------------------------------------------
    // LÓGICA DE DESTAQUE DE DADOS (Azul = Leitura, Verde = Escrita)
    // ---------------------------------------------------------
    int data_addr1 = -1;
    int data_addr2 = -1;
    const char* data_color = C_RST;

    // Apenas aplica se a CPU já executou pelo menos 1 ciclo
    if (cpu->ciclos > 0) {
        if (cpu->ir == OP_ST || cpu->ir == OP_STR) {
            // Escrita de dados (Verde)
            data_addr2 = cpu->mar;
            data_addr1 = cpu->mar - 1;
            data_color = C_MWRITE;
        } else if (cpu->ir == OP_LD || cpu->ir == OP_LDR) {
            // Leitura de dados (Azul)
            data_addr2 = cpu->mar;
            data_addr1 = cpu->mar - 1;
            data_color = C_MREAD;
        }
    }

    // 3. MAPA DE MEMÓRIA
    printf("\n %s■ MAPA DE MEMÓRIA%s\n", C_SEC, C_RST);
    
    printf("        %s", C_MCOL);
    for(int c=0; c<16; c++) printf("%02X ", c);
    printf("%s\n", C_RST);
    
    printf("      %s┌─────────────────────────────────────────────────┐%s\n", C_MROW, C_RST);

    for (int i = 0; i < 256; i += 16) {
        printf("   %s%02X │ %s", C_MROW, i, C_RST);
        
        for (int j = 0; j < 16; j++) {
            int addr = i + j;
            
            // 1ª Prioridade: A próxima instrução a ser executada (Branco)
            if (cpu->rodando && addr >= cpu->pc && addr < (cpu->pc + inst_len)) {
                printf("%s%02X%s ", C_MPC, cpu->memoria[addr], C_RST);
            } 
            // 2ª Prioridade: Dados acessados no último ciclo (Verde ou Azul)
            else if (addr == data_addr1 || addr == data_addr2) {
                printf("%s%02X%s ", data_color, cpu->memoria[addr], C_RST);
            } 
            // 3ª Prioridade: Zero-Dimming (Apaga os zeros)
            else if (cpu->memoria[addr] == 0x00) {
                printf("%s00%s ", C_MZER, C_RST);
            } 
            // 4ª Prioridade: Valores de dados intocados
            else {
                printf("%s%02X%s ", C_MVAL, cpu->memoria[addr], C_RST);
            }
        }
        printf("\n");
    }

    printf("      %s└─────────────────────────────────────────────────┘%s\n", C_MROW, C_RST);

    // 4. RODAPÉ
    printf("\n");
    if (cpu->rodando) {
        if (delay_ms > 0) {
            // Modo Automático
            printf(" %s >> Executando modo AUTO (%d ms/ciclo)... Pressione CTRL+C para forçar parada %s\n", C_FOOT, delay_ms, C_RST);
            fflush(stdout); 
            
            usleep(delay_ms * 1000); 
        } else {
            // Modo Manual
            printf(" %s >> Pressione [ENTER] para avançar o ciclo (ou CTRL+C para sair) %s\n", C_FOOT, C_RST);
            int c;
            while ((c = getchar()) != '\n' && c != EOF); 
        }
    } else {
        printf(" %s >> EXECUÇÃO FINALIZADA (HLT ENCONTRADO). Pressione [ENTER] para sair %s\n", C_ERR, C_RST);
        int c;
        while ((c = getchar()) != '\n' && c != EOF); 
    }
}