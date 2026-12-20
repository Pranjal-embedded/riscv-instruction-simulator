#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "debugger.h"
#include "memory.h"

#define MAX_BP 16
static uint32_t bps[MAX_BP];
static int nbp = 0;

static int is_bp(uint32_t pc)
{
    for (int i = 0; i < nbp; i++) if (bps[i] == pc) return 1;
    return 0;
}

static void help(void)
{
    puts("Commands:\n"
         "  step | s            execute one instruction\n"
         "  continue | c        run until breakpoint or halt\n"
         "  break <addr> | b    set breakpoint (e.g. b 0x9c)\n"
         "  delete <addr>       remove breakpoint\n"
         "  list                show breakpoints\n"
         "  regs | r            show all 32 registers and PC\n"
         "  mem <addr> [n]      dump n bytes (default 64)\n"
         "  trace on|off        toggle instruction trace\n"
         "  quit | q            leave the debugger");
}

static void dump_mem(uint32_t addr, uint32_t n)
{
    for (uint32_t i = 0; i < n; i += 16) {
        printf("0x%08x: ", addr + i);
        for (uint32_t j = i; j < i + 16 && j < n; j++)
            printf("%02x ", mem_read8(addr + j));
        printf("\n");
    }
    mem_error = 0;
}

void debugger_run(CPU *c)
{
    char line[128], cmd[16], a1[32], a2[32];
    puts("RV32I debugger. Type 'help' for commands.");

    while (c->running) {
        uint32_t inst = mem_read32(c->pc);
        mem_error = 0;
        printf("(dbg) pc=0x%08x inst=0x%08x > ", c->pc, inst);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;

        cmd[0] = a1[0] = a2[0] = 0;
        int k = sscanf(line, "%15s %31s %31s", cmd, a1, a2);
        if (k < 1) continue;

        if (!strcmp(cmd, "step") || !strcmp(cmd, "s")) {
            cpu_step(c);
        } else if (!strcmp(cmd, "continue") || !strcmp(cmd, "c")) {
            do { cpu_step(c); } while (c->running && !is_bp(c->pc));
            if (c->running) printf("Breakpoint hit at 0x%08x\n", c->pc);
        } else if (!strcmp(cmd, "break") || !strcmp(cmd, "b")) {
            if (k < 2) puts("usage: break <addr>");
            else if (nbp >= MAX_BP) puts("too many breakpoints");
            else { bps[nbp++] = (uint32_t)strtoul(a1, NULL, 0); printf("Breakpoint %d at 0x%08x\n", nbp, bps[nbp-1]); }
        } else if (!strcmp(cmd, "delete")) {
            uint32_t a = (uint32_t)strtoul(a1, NULL, 0);
            for (int i = 0; i < nbp; i++)
                if (bps[i] == a) { bps[i] = bps[--nbp]; printf("Removed 0x%08x\n", a); break; }
        } else if (!strcmp(cmd, "list")) {
            for (int i = 0; i < nbp; i++) printf("  %d: 0x%08x\n", i + 1, bps[i]);
        } else if (!strcmp(cmd, "regs") || !strcmp(cmd, "r")) {
            cpu_dump_regs(c);
        } else if (!strcmp(cmd, "mem") || !strcmp(cmd, "m")) {
            if (k < 2) puts("usage: mem <addr> [n]");
            else dump_mem((uint32_t)strtoul(a1, NULL, 0), k >= 3 ? (uint32_t)strtoul(a2, NULL, 0) : 64);
        } else if (!strcmp(cmd, "trace")) {
            c->trace = !strcmp(a1, "on");
            printf("trace %s\n", c->trace ? "on" : "off");
        } else if (!strcmp(cmd, "help") || !strcmp(cmd, "h")) {
            help();
        } else if (!strcmp(cmd, "quit") || !strcmp(cmd, "q")) {
            return;
        } else {
            puts("Unknown command. Type 'help'.");
        }
    }
    if (!c->running) puts("Program halted.");
}
