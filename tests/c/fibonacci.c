#include "common.h"

int main(void)
{
    int a = 0, b = 1;
    print_str("Fibonacci:");
    for (int i = 0; i < 10; i++) {
        putc_(' ');
        print_num(a);
        int t = a + b; a = b; b = t;
    }
    putc_('\n');
    return 0;
}
