#include "reader/reader.h"
#include "cpu/cpu.h"
#include "tui/tui.h"

int main(int argc, char *argv[]) {
    // 1. Checa se o argumento do arquivo foi fornecido
    if (argc < 2) {
        fprintf(stderr, "Erro: Arquivo de programa nao especificado.\n");
        fprintf(stderr, "Uso correto: %s <caminho_para_o_arquivo.txt> [tempo_ms]\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *programa = argv[1];
    
    // Define o delay padrão como 0 (Modo Manual via [ENTER])
    int delay_ms = 0; 
    if (argc >= 3) {
        delay_ms = atoi(argv[2]); // Converte o 3º argumento para inteiro
    }

    CPU cpu;

    cpu.pc = 0; cpu.rodando = 1; cpu.ciclos = 0;
    cpu.e = 0; cpu.l = 0; cpu.g = 0;
    cpu.mbr = 0; cpu.mar = 0; cpu.imm = 0;
    cpu.ir = 0; cpu.ro0 = 0; cpu.ro1 = 0;

    for (int i = 0; i < 256; i++) cpu.memoria[i] = 0xFF;
    for (int i = 0; i < 8;   i++) cpu.reg[i]     = 0xFFFF;

    load_program(&cpu, programa);

    // Passamos o delay_ms para a TUI saber como se comportar
    show_state(&cpu, delay_ms); 
    clear_screen(); // Remova ou ajuste dependendo de como sua TUI limpa a tela

    while (cpu.rodando) {
        fetch(&cpu);
        decode(&cpu);
        execute(&cpu);
        show_state(&cpu, delay_ms);
        clear_screen();
    }

    return EXIT_SUCCESS;
}