#include <stdio.h>

int main(void)
{
    char letters[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    short shorts[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    int integers[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    unsigned long long wide[] = {'M', 'A', 'I', '3', '0', '4', '\0'};

    printf("char: %s\n", letters);
    printf("short: %s\n", shorts);
    printf("int: %s\n", integers);
    printf("unsigned long long: %s\n", wide);
    return 0;
}
