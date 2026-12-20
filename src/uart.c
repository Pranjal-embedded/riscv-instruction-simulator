#include <stdio.h>
#include "uart.h"

/* A store to UART_ADDR ends up here: print the character on the terminal. */
void uart_putc(char c)
{
    putchar(c);
    fflush(stdout);
}
