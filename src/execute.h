#ifndef EXECUTE_H
#define EXECUTE_H
#include "cpu.h"
#include "decode.h"

/* Executes one decoded instruction, updates registers/memory/PC.
   Returns the mnemonic (for trace output). */
const char *execute(CPU *c, const Decoded *d);

#endif
