#ifndef TUI_H
#define TUI_H

#define CLEAR_SCREEN "\033[2J"
#define CURSOR_HOME  "\033[H"

// ==========================================
// TEMA: CYBERPUNK / MODERN TERMINAL (256 Cores)
// ==========================================
#define C_RST   "\033[0m"

// Cabeçalho e Seções
#define C_ACC   "\033[38;5;63m"             // Azul/Roxo (Bordas)
#define C_TITLE "\033[1;38;5;15;48;5;63m"   // Branco com fundo Azul (Título)
#define C_SEC   "\033[1;38;5;213m"          // Rosa/Magenta (Títulos das seções)

// Registradores
#define C_RLBL  "\033[38;5;42m"             // Verde Mint (Nomes dos registradores)
#define C_RVAL  "\033[1;38;5;119m"          // Verde Brilhante (Valores)

// Unidade de Controle
#define C_CLBL  "\033[38;5;81m"             // Ciano (Nomes de controle)
#define C_CVAL  "\033[1;38;5;123m"          // Ciano Brilhante (Valores)

// Flags (Coloração Condicional)
#define C_ON    "\033[1;38;5;46m"           // Verde Neon (Flag ativa)
#define C_OFF   "\033[38;5;240m"            // Cinza Escuro (Flag inativa)

// Mapa de Memória
#define C_MCOL  "\033[38;5;220m"            // Amarelo (Colunas 00-0F)
#define C_MROW  "\033[38;5;243m"            // Cinza Claro (Linhas de endereço e borda)
#define C_MZER  "\033[38;5;236m"            // Cinza Muito Escuro (Bytes 00 - "Zero Dimming")
#define C_MVAL  "\033[1;38;5;255m"          // Branco Brilhante (Código/Dados válidos)
#define C_MPC   "\033[1;38;5;15;48;5;196m"  // Branco com Fundo Vermelho (Program Counter)

// Rodapé
#define C_FOOT  "\033[1;38;5;15;48;5;238m"  // Branco no Cinza (Status bar)
#define C_ERR   "\033[1;38;5;15;48;5;124m"  // Branco no Vermelho Escuro (Halt)

// Destaca dados em leitura e escrita 
#define C_MREAD  "\033[38;5;15;48;5;21m"   // Texto Branco, Fundo Azul (Leitura de Dados)
#define C_MWRITE "\033[38;5;16;48;5;46m"   // Texto Preto, Fundo Verde Brilhante (Escrita de Dados)

#include "../cpu/cpu.h"

void clear_screen();
void print_header();
void show_state(CPU *cpu, int delay_ms);

#endif /* TUI_H */