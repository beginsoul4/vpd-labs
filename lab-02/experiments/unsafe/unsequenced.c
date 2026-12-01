#include <stdio.h>

#define GOOD_SQUARE(x) ((x) * (x))

int main(void)
{
    int b = 7;
    int a = b++ + ++b;
    int i = 4;
    int square = GOOD_SQUARE(i++);
    printf("%d %d\n", a, square);
    return 0;
}
