#include <stdio.h>

#define PRINT_CODES(array)                                                \
    do {                                                                 \
        for (size_t i = 0; i < sizeof(array) / sizeof((array)[0]); ++i) { \
            printf("%c", (int)(array)[i]);                               \
        }                                                                \
        printf(" (sizeof = %zu)\n", sizeof(array));                      \
    } while (0)

int main(void)
{
    char letters[] = {'M', 'A', 'I', '3', '0', '4'};
    short shorts[] = {'M', 'A', 'I', '3', '0', '4'};
    int integers[] = {'M', 'A', 'I', '3', '0', '4'};
    unsigned long long wide[] = {'M', 'A', 'I', '3', '0', '4'};

    PRINT_CODES(letters);
    PRINT_CODES(shorts);
    PRINT_CODES(integers);
    PRINT_CODES(wide);
    return 0;
}
