#include <stdio.h>

int main(void)
{
    auto int local_value = 304;
    register int counter = 0;
    ++counter;
    printf("auto int=%d register int=%d\n", local_value, counter);
    return 0;
}
