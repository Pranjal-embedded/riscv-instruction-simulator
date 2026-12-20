#ifndef MEMORY_H
#define MEMORY_H
#include <stdint.h>
#include <stddef.h>

#define MEM_SIZE  (1u << 20)        /* 1 MB RAM at address 0x00000000 */
#define UART_ADDR 0x10000000u       /* memory-mapped UART (write-only) */

extern int      mem_error;          /* set to 1 on an out-of-range access */
extern uint32_t mem_error_addr;

void     mem_init(void);
uint8_t  mem_read8(uint32_t addr);
uint16_t mem_read16(uint32_t addr);
uint32_t mem_read32(uint32_t addr);
void     mem_write8(uint32_t addr, uint8_t v);
void     mem_write16(uint32_t addr, uint16_t v);
void     mem_write32(uint32_t addr, uint32_t v);
int      mem_load(uint32_t addr, const uint8_t *data, size_t n);

#endif
