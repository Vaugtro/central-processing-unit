# CPU Von Neumann - Simulador em C

### O Trabalho foi feito por Davi José Nunes e Victor Augusto Guimarães

## Como compilar

### Com gcc:
`gcc -g -Wall -Iinclude src/main.c src/cpu/cpu.c src/cpu/opcode/opcode.c src/reader/reader.c src/tui/tui.c -o simulador`
### Com make:
`make`

## Como executar
O simulador, por padrão, PRECISA apontar para um programa, se não emite erro.

Para executar um programa em específico: `./simulador caminhos/para/seu_programa.txt`

Ex.: `./simulador ./programas/1-teste.txt`

O Programa possilita também um modo automatico opcional, onde deve ser colocado o tempo de execução do ciclo, em ms, após o programa. Se não for informado, cada ciclo executa manualmente, pressionando o botão ENTER.

Ex.: `./simulador ./programas/1-teste.txt 1000` onde 1000 remete a 1000 ms.

## Onde foi usado IA?

- Para auxiliar no desenvolvimento, utilizamos IA para gerar o código assembly dos exercícios 2 e 5 para testes.
- Para comentários no código.
- Para personalizar o código e visual do TUI.
- Para criar o modo automático de execução.
- Script para parsear o makefile em comando gcc, já que separamos os arquivos em responsabilidades para facilitar a construção do programa, e para facilitar para o professor avaliador que está acostumado a utilizar amplamente o `gcc` na avaliação das atividades.

Todo o código além da customização do TUI, e para automatizar a execução dos ciclos, foi de autoria dos alunos.