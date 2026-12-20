#ifndef DECODE_H
#define DECODE_H
#include <stdint.h>

typedef struct {
    uint32_t inst;
    uint32_t opcode, rd, rs1, rs2, funct3, funct7;
    int32_t  imm;        /* sign-extended immediate (format depends on opcode) */
} Decoded;

Decoded decode(uint32_t inst);

#endif
