#ifndef READER_H
#define READER_H

# include "../cpu/cpu.h"
# include "../cpu/opcode/opcode.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int get_opcode(const char *mnemonic);
void load_program(CPU *cpu, const char *program_name);

#endif /* READER_H */