#ifndef STATS_H
#define STATS_H
#include <stdint.h>
void stats_record(uint32_t opcode);
void stats_print(void);
#endif
