#ifndef COMMON_H
#define COMMON_H
#define UART (*(volatile char *)0x10000000)

static void putc_(char c) { UART = c; }
static void print_str(const char *s) { while (*s) UART = *s++; }
static void print_num(int n)
{
    char buf[12]; int i = 0;
    if (n < 0) { UART = '-'; n = -n; }
    if (n == 0) { UART = '0'; return; }
    while (n > 0) { buf[i++] = '0' + (n % 10); n /= 10; }
    while (i > 0) UART = buf[--i];
}
#endif
