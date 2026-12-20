#include "decode.h"

/* Sign-extend the low `bits` bits of v to 32 bits. */
static int32_t sext(uint32_t v, int bits)
{
    uint32_t m = 1u << (bits - 1);
    return (int32_t)((v ^ m) - m);
}

Decoded decode(uint32_t inst)
{
    Decoded d;
    d.inst   = inst;
    d.opcode = inst & 0x7f;
    d.rd     = (inst >> 7)  & 0x1f;
    d.funct3 = (inst >> 12) & 0x07;
    d.rs1    = (inst >> 15) & 0x1f;
    d.rs2    = (inst >> 20) & 0x1f;
    d.funct7 = (inst >> 25) & 0x7f;
    d.imm    = 0;

    switch (d.opcode) {
    case 0x13: case 0x03: case 0x67: case 0x73:      /* I-type */
        d.imm = sext(inst >> 20, 12);
        break;
    case 0x23:                                       /* S-type */
        d.imm = sext(((inst >> 25) << 5) | ((inst >> 7) & 0x1f), 12);
        break;
    case 0x63: {                                     /* B-type */
        uint32_t raw = ((inst >> 31) << 12) | (((inst >> 7) & 1) << 11) |
                       (((inst >> 25) & 0x3f) << 5) | (((inst >> 8) & 0xf) << 1);
        d.imm = sext(raw, 13);
        break;
    }
    case 0x37: case 0x17:                            /* U-type */
        d.imm = (int32_t)(inst & 0xfffff000u);
        break;
    case 0x6f: {                                     /* J-type */
        uint32_t raw = ((inst >> 31) << 20) | (((inst >> 12) & 0xff) << 12) |
                       (((inst >> 20) & 1) << 11) | (((inst >> 21) & 0x3ff) << 1);
        d.imm = sext(raw, 21);
        break;
    }
    default: break;                                  /* R-type: no immediate */
    }
    return d;
}
