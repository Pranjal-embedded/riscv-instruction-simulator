#include "common.h"

int fact(int n) { return (n <= 1) ? 1 : n * fact(n - 1); }

int main(void)
{
    print_str("Factorial of 5 = ");
    print_num(fact(5));
    putc_('\n');
    return 0;
}
