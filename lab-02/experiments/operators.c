#include <stdio.h>

int main(void)
{
    int a = 3, b = 7;
    int first = a+++b;
    int second = b---a;
    printf("a+++b: %d, a=%d\n", first, a);
    printf("b---a: %d, b=%d\n", second, b);

    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);
    printf("1 << 1 + 1 = %u\n", 1u << (1 + 1));
    printf("(1 << 1) + 1 = %u\n", (1u << 1) + 1);
    printf("3 < 7 == 1: %d\n", (3 < 7) == 1);
    printf("6 & 3 ^ 1: %u\n", (6u & 3u) ^ 1u);
    printf("1 || 0 && 0: %d\n", 1 || (0 && 0));
    return 0;
}
