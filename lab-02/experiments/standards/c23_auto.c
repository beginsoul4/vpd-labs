#include <stdio.h>

int main(void)
{
    auto inferred_value = 304;
    printf("%d\n", inferred_value);
    return inferred_value != 304;
}
