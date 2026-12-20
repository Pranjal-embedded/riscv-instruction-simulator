#ifndef LOADER_H
#define LOADER_H
#include <stdint.h>
/* Loads a RISC-V ELF32 or a raw .bin (placed at address 0) into memory.
   Returns 0 on success and stores the start address in *entry. */
int load_program(const char *path, uint32_t *entry);
#endif
