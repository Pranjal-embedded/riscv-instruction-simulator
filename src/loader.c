#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loader.h"
#include "memory.h"

static uint32_t rd32(const uint8_t *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }

int load_program(const char *path, uint32_t *entry)
{
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return -1; }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc(size > 0 ? size : 1);
    if (!buf || fread(buf, 1, size, f) != (size_t)size) {
        fprintf(stderr, "Cannot read %s\n", path);
        fclose(f); free(buf); return -1;
    }
    fclose(f);

    int rc = 0;
    if (size >= 52 && memcmp(buf, "\x7f""ELF", 4) == 0) {
        if (buf[4] != 1 || rd16(buf + 18) != 0xF3) {
            fprintf(stderr, "Not a 32-bit RISC-V ELF file\n");
            rc = -1;
        } else {
            *entry = rd32(buf + 24);
            uint32_t phoff = rd32(buf + 28);
            uint16_t phentsize = rd16(buf + 42), phnum = rd16(buf + 44);
            for (int i = 0; i < phnum && rc == 0; i++) {
                const uint8_t *ph = buf + phoff + (uint32_t)i * phentsize;
                if (rd32(ph) != 1) continue;                    /* PT_LOAD only */
                uint32_t off = rd32(ph + 4), paddr = rd32(ph + 12), filesz = rd32(ph + 16);
                if ((long)off + filesz > size || mem_load(paddr, buf + off, filesz) != 0) {
                    fprintf(stderr, "Segment does not fit in simulated memory\n");
                    rc = -1;
                }
            }
        }
    } else {                                                    /* raw binary at 0 */
        *entry = 0;
        if (mem_load(0, buf, size) != 0) {
            fprintf(stderr, "Binary is larger than simulated memory\n");
            rc = -1;
        }
    }
    free(buf);
    return rc;
}
