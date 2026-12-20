#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "debugger.h"
#include "loader.h"
#include "memory.h"
#include "stats.h"

static void usage(const char *p)
{
    fprintf(stderr,
        "Usage: %s <program.elf|program.bin> [options]\n"
        "  --trace       print every executed instruction\n"
        "  --debug       start in the interactive debugger\n"
        "  --max <N>     stop after N instructions (catch infinite loops)\n"
        "  --quiet       do not print the summary at the end\n", p);
}

int main(int argc, char **argv)
{
    if (argc < 2) { usage(argv[0]); return 1; }

    int trace = 0, debug = 0, quiet = 0;
    uint64_t max_instr = 0;
    for (int i = 2; i < argc; i++) {
        if      (!strcmp(argv[i], "--trace")) trace = 1;
        else if (!strcmp(argv[i], "--debug")) debug = 1;
        else if (!strcmp(argv[i], "--quiet")) quiet = 1;
        else if (!strcmp(argv[i], "--max") && i + 1 < argc) max_instr = strtoull(argv[++i], NULL, 0);
        else { usage(argv[0]); return 1; }
    }

    uint32_t entry = 0;
    mem_init();
    if (load_program(argv[1], &entry) != 0) return 1;

    CPU cpu;
    cpu_init(&cpu, entry);
    cpu.trace = trace;

    if (debug) debugger_run(&cpu);
    else       cpu_run(&cpu, max_instr);

    if (!quiet) {
        printf("\n--- Simulation finished ---\n");
        printf("Exit code (a0): %u\n", cpu.regs[10]);
        printf("Total instructions: %llu\n", (unsigned long long)cpu.icount);
        stats_print();
    }
    return cpu.fault ? 255 : (int)(cpu.regs[10] & 0xff);
}
