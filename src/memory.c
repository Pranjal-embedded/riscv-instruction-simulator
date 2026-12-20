#include <string.h>
#include "memory.h"
#include "uart.h"

static uint8_t ram[MEM_SIZE];
int      mem_error = 0;
uint32_t mem_error_addr = 0;

void mem_init(void) { memset(ram, 0, sizeof ram); mem_error = 0; }

static int in_range(uint32_t addr, uint32_t n)
{
    if ((uint64_t)addr + n > MEM_SIZE) {
        mem_error = 1;
        mem_error_addr = addr;
        return 0;
    }
    return 1;
}

/* RISC-V is little-endian: least significant byte at the lowest address. */
uint8_t mem_read8(uint32_t a)
{
    return in_range(a, 1) ? ram[a] : 0;
}

uint16_t mem_read16(uint32_t a)
{
    if (!in_range(a, 2)) return 0;
    return (uint16_t)(ram[a] | (ram[a + 1] << 8));
}

uint32_t mem_read32(uint32_t a)
{
    if (!in_range(a, 4)) return 0;
    return (uint32_t)ram[a] | ((uint32_t)ram[a + 1] << 8) |
           ((uint32_t)ram[a + 2] << 16) | ((uint32_t)ram[a + 3] << 24);
}

void mem_write8(uint32_t a, uint8_t v)
{
    if (a == UART_ADDR) { uart_putc(v); return; }
    if (in_range(a, 1)) ram[a] = v;
}

void mem_write16(uint32_t a, uint16_t v)
{
    if (a == UART_ADDR) { uart_putc(v & 0xff); return; }
    if (!in_range(a, 2)) return;
    ram[a] = v & 0xff;
    ram[a + 1] = v >> 8;
}

void mem_write32(uint32_t a, uint32_t v)
{
    if (a == UART_ADDR) { uart_putc(v & 0xff); return; }
    if (!in_range(a, 4)) return;
    ram[a]     = v & 0xff;
    ram[a + 1] = (v >> 8) & 0xff;
    ram[a + 2] = (v >> 16) & 0xff;
    ram[a + 3] = (v >> 24) & 0xff;
}

int mem_load(uint32_t addr, const uint8_t *data, size_t n)
{
    if ((uint64_t)addr + n > MEM_SIZE) return -1;
    memcpy(&ram[addr], data, n);
    return 0;
}
