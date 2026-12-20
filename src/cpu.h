#ifndef CPU_H
#define CPU_H
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t regs[32];   /* x0..x31 (x0 is always 0) */
    uint32_t pc;
    int      running;    /* 0 = halted */
    int      fault;      /* 1 = stopped because of an error */
    int      trace;      /* print every executed instruction */
    uint64_t icount;     /* instructions executed */
} CPU;

void        cpu_init(CPU *c, uint32_t entry);
void        cpu_step(CPU *c);
void        cpu_run(CPU *c, uint64_t max_instr);   /* max_instr = 0 -> no limit */
void        cpu_dump_regs(const CPU *c);
const char *reg_name(unsigned n);

#endif
