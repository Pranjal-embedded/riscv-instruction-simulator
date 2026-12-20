#include <stdio.h>
#include <stdint.h>
#include "execute.h"
#include "memory.h"

static uint32_t mul_op(unsigned f3, uint32_t a, uint32_t b, const char **n)
{
    int32_t sa = (int32_t)a, sb = (int32_t)b;
    switch (f3) {
    case 0: *n = "mul";    return a * b;
    case 1: *n = "mulh";   return (uint32_t)(((int64_t)sa * (int64_t)sb) >> 32);
    case 2: *n = "mulhsu"; return (uint32_t)(((int64_t)sa * (int64_t)b) >> 32);
    case 3: *n = "mulhu";  return (uint32_t)(((uint64_t)a * (uint64_t)b) >> 32);
    case 4: *n = "div";
        if (b == 0) return 0xffffffffu;
        if (sa == INT32_MIN && sb == -1) return a;
        return (uint32_t)(sa / sb);
    case 5: *n = "divu";   return b == 0 ? 0xffffffffu : a / b;
    case 6: *n = "rem";
        if (b == 0) return a;
        if (sa == INT32_MIN && sb == -1) return 0;
        return (uint32_t)(sa % sb);
    default: *n = "remu";  return b == 0 ? a : a % b;
    }
}

const char *execute(CPU *c, const Decoded *d)
{
    uint32_t *R = c->regs;
    uint32_t a = R[d->rs1], b = R[d->rs2];
    int32_t  imm = d->imm;
    uint32_t next = c->pc + 4, res = 0, addr;
    int wr = 0, bad = 0;
    const char *n = "???";

    switch (d->opcode) {
    case 0x37: n = "lui";   res = (uint32_t)imm; wr = 1; break;
    case 0x17: n = "auipc"; res = c->pc + (uint32_t)imm; wr = 1; break;
    case 0x6f: n = "jal";   res = c->pc + 4; wr = 1; next = c->pc + (uint32_t)imm; break;
    case 0x67: n = "jalr";  res = c->pc + 4; wr = 1; next = (a + (uint32_t)imm) & ~1u; break;

    case 0x63: {                                        /* branches */
        int t = 0;
        switch (d->funct3) {
        case 0: n = "beq";  t = (a == b); break;
        case 1: n = "bne";  t = (a != b); break;
        case 4: n = "blt";  t = ((int32_t)a <  (int32_t)b); break;
        case 5: n = "bge";  t = ((int32_t)a >= (int32_t)b); break;
        case 6: n = "bltu"; t = (a <  b); break;
        case 7: n = "bgeu"; t = (a >= b); break;
        default: bad = 1;
        }
        if (t) next = c->pc + (uint32_t)imm;
        break;
    }

    case 0x03:                                          /* loads */
        addr = a + (uint32_t)imm; wr = 1;
        switch (d->funct3) {
        case 0: n = "lb";  res = (uint32_t)(int32_t)(int8_t)mem_read8(addr);   break;
        case 1: n = "lh";  res = (uint32_t)(int32_t)(int16_t)mem_read16(addr); break;
        case 2: n = "lw";  res = mem_read32(addr); break;
        case 4: n = "lbu"; res = mem_read8(addr);  break;
        case 5: n = "lhu"; res = mem_read16(addr); break;
        default: bad = 1; wr = 0;
        }
        break;

    case 0x23:                                          /* stores */
        addr = a + (uint32_t)imm;
        switch (d->funct3) {
        case 0: n = "sb"; mem_write8(addr, (uint8_t)b);   break;
        case 1: n = "sh"; mem_write16(addr, (uint16_t)b); break;
        case 2: n = "sw"; mem_write32(addr, b);           break;
        default: bad = 1;
        }
        break;

    case 0x13: {                                        /* ALU with immediate */
        uint32_t sh = (uint32_t)imm & 0x1f;
        wr = 1;
        switch (d->funct3) {
        case 0: n = "addi";  res = a + (uint32_t)imm; break;
        case 2: n = "slti";  res = ((int32_t)a < imm); break;
        case 3: n = "sltiu"; res = (a < (uint32_t)imm); break;
        case 4: n = "xori";  res = a ^ (uint32_t)imm; break;
        case 6: n = "ori";   res = a | (uint32_t)imm; break;
        case 7: n = "andi";  res = a & (uint32_t)imm; break;
        case 1: n = "slli";  res = a << sh; break;
        case 5:
            if (d->funct7 & 0x20) { n = "srai"; res = (uint32_t)((int32_t)a >> sh); }
            else                  { n = "srli"; res = a >> sh; }
            break;
        }
        break;
    }

    case 0x33:                                          /* register-register */
        wr = 1;
        if (d->funct7 == 0x01) { res = mul_op(d->funct3, a, b, &n); break; }
        if (d->funct7 != 0x00 && d->funct7 != 0x20) { bad = 1; wr = 0; break; }
        switch (d->funct3) {
        case 0: if (d->funct7) { n = "sub"; res = a - b; } else { n = "add"; res = a + b; } break;
        case 1: n = "sll";  res = a << (b & 31); break;
        case 2: n = "slt";  res = ((int32_t)a < (int32_t)b); break;
        case 3: n = "sltu"; res = (a < b); break;
        case 4: n = "xor";  res = a ^ b; break;
        case 5:
            if (d->funct7) { n = "sra"; res = (uint32_t)((int32_t)a >> (b & 31)); }
            else           { n = "srl"; res = a >> (b & 31); }
            break;
        case 6: n = "or";   res = a | b; break;
        case 7: n = "and";  res = a & b; break;
        }
        break;

    case 0x0f: n = "fence"; break;                      /* no-op in this simulator */

    case 0x73:
        if (d->funct3 == 0 && (imm == 0 || imm == 1)) {
            n = imm ? "ebreak" : "ecall";
            c->running = 0;                             /* ecall/ebreak = halt */
        } else bad = 1;
        break;

    default: bad = 1;
    }

    if (bad) {
        fprintf(stderr, "Illegal/unsupported instruction 0x%08x at PC=0x%08x\n",
                d->inst, c->pc);
        c->running = 0;
        c->fault = 1;
        return "illegal";
    }

    if (wr && d->rd != 0) R[d->rd] = res;               /* x0 stays 0 */
    c->pc = next;
    return n;
}
