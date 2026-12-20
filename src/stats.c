#include <stdio.h>
#include "stats.h"

enum { S_ALU_R, S_ALU_I, S_LOAD, S_STORE, S_BRANCH, S_JUMP, S_UPPER, S_SYS, S_N };
static uint64_t count[S_N];
static const char *label[S_N] = {
    "R-type (reg-reg)", "I-type (ALU imm)", "Load", "Store",
    "Branch", "Jump (jal/jalr)", "Upper (lui/auipc)", "System/fence"
};

void stats_record(uint32_t op)
{
    switch (op) {
    case 0x33: count[S_ALU_R]++;  break;
    case 0x13: count[S_ALU_I]++;  break;
    case 0x03: count[S_LOAD]++;   break;
    case 0x23: count[S_STORE]++;  break;
    case 0x63: count[S_BRANCH]++; break;
    case 0x6f: case 0x67: count[S_JUMP]++; break;
    case 0x37: case 0x17: count[S_UPPER]++; break;
    default:   count[S_SYS]++;    break;
    }
}

void stats_print(void)
{
    for (int i = 0; i < S_N; i++)
        printf("  %-18s %llu\n", label[i], (unsigned long long)count[i]);
}
