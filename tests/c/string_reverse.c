#include "common.h"

static char s[] = "hello";

int main(void)
{
    int len = 0;
    while (s[len]) len++;
    for (int i = 0; i < len / 2; i++) { char t = s[i]; s[i] = s[len - 1 - i]; s[len - 1 - i] = t; }
    print_str("Reversed: ");
    print_str(s);
    putc_('\n');
    return 0;
}
