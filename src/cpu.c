#include <string.h>
#include "cpu.h"
#include "decode.h"
#include "execute.h"
#include "memory.h"
#include "stats.h"

static const char *abi[32] = {
    "zero","ra","sp","gp","tp","t0","t1","t2","s0","s1","a0","a1","a2","a3","a4","a5",
    "a6","a7","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11","t3","t4","t5","t6"
};

const char *reg_name(unsigned n) { 
    return abi[n & 31];   //n & 0b11111 bit mask so result in range 0–31.
}

void cpu_init(CPU *c, uint32_t entry)
{
    memset(c, 0, sizeof *c);
    c->pc = entry;
    c->running = 1;
}

void cpu_step(CPU *c)
{
    uint32_t pc   = c->pc;
    uint32_t inst = mem_read32(pc);                    /* FETCH */
    if (mem_error) {
        fprintf(stderr, "Memory fault: instruction fetch at 0x%08x\n", pc);
        c->running = 0; c->fault = 1; mem_error = 0;
        return;
    }

    Decoded d = decode(inst);                          /* DECODE */
    uint32_t old = c->regs[d.rd];                      /* save for trace */
    const char *name = execute(c, &d);                 /* EXECUTE */

    if (mem_error) {
        fprintf(stderr, "Memory fault: access to 0x%08x (PC=0x%08x)\n", mem_error_addr, pc);
        c->running = 0; c->fault = 1; mem_error = 0;
        return;
    }
    if (c->fault) return;

    c->icount++;
    stats_record(d.opcode);

    if (c->trace) {
        printf("PC=0x%08x  0x%08x  %-6s", pc, inst, name);
        if (d.opcode == 0x63)
            printf(" %s", c->pc != pc + 4 ? "taken -> PC=" : "not taken");
        if (d.opcode == 0x63 && c->pc != pc + 4) printf("0x%08x", c->pc);
        if (d.opcode == 0x23) {
            uint32_t addr = c->regs[d.rs1] + (uint32_t)d.imm;
            uint32_t v = c->regs[d.rs2];
            if (d.funct3 == 0) v &= 0xff; else if (d.funct3 == 1) v &= 0xffff;
            printf(" mem[0x%08x] = 0x%x", addr, v);
        }
        if (d.rd != 0 && c->regs[d.rd] != old)
            printf(" %s: 0x%08x -> 0x%08x", reg_name(d.rd), old, c->regs[d.rd]);
        if (d.opcode == 0x6f || d.opcode == 0x67) printf("  (PC -> 0x%08x)", c->pc);
        printf("\n");
    }
    c->regs[0] = 0;
}

void cpu_run(CPU *c, uint64_t max_instr)
{
    while (c->running) {
        cpu_step(c);
        if (max_instr && c->icount >= max_instr && c->running) {
            fprintf(stderr, "Stopped: reached instruction limit (%llu)\n",
                    (unsigned long long)max_instr);
            c->running = 0;
            c->fault = 1;
        }
    }
}

void cpu_dump_regs(const CPU *c)
{
    for (int i = 0; i < 32; i++) {
        printf("x%-2d %-4s = 0x%08x", i, abi[i], c->regs[i]);
        printf((i % 4 == 3) ? "\n" : "   ");
    }
    printf("pc        = 0x%08x\n", c->pc);
}
