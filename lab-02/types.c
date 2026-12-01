#include "demos.h"

#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#define SHOW_SIZE(type) printf("sizeof(%s) = %zu\n", #type, sizeof(type))

void show_types(void)
{
    SHOW_SIZE(char);
    SHOW_SIZE(signed char);
    SHOW_SIZE(unsigned char);
    SHOW_SIZE(short);
    SHOW_SIZE(unsigned short);
    SHOW_SIZE(int);
    SHOW_SIZE(unsigned int);
    SHOW_SIZE(long);
    SHOW_SIZE(unsigned long);
    SHOW_SIZE(long long);
    SHOW_SIZE(unsigned long long);
    SHOW_SIZE(float);
    SHOW_SIZE(double);
    SHOW_SIZE(long double);
    SHOW_SIZE(void *);
    SHOW_SIZE(uint8_t);
    SHOW_SIZE(uint16_t);
    SHOW_SIZE(uint32_t);
    SHOW_SIZE(uint64_t);

    printf("CHAR_BIT = %d\n", CHAR_BIT);
    printf("INT_MIN = %d, INT_MAX = %d, UINT_MAX = %u\n", INT_MIN, INT_MAX, UINT_MAX);
    printf("UINT8_MAX = %u, UINT32_MAX = %" PRIu32 ", UINT64_MAX = %" PRIu64 "\n",
           (unsigned)UINT8_MAX, UINT32_MAX, UINT64_MAX);

    const unsigned decimal = 304, octal = 0460, hexadecimal = 0x130;
    const bool equal = decimal == octal && octal == hexadecimal;
    printf("304: dec=%u oct=%o hex=%X, equal=%s\n",
           decimal, decimal, decimal, equal ? "yes" : "no");

    for (unsigned power = 0; power <= 20; ++power) {
        printf("2^%u = %" PRIu64 "\n", power, UINT64_C(1) << power);
    }
    printf("2^32 = %" PRIu64 "\n", UINT64_C(1) << 32);
    printf("2^48 = %" PRIu64 "\n", UINT64_C(1) << 48);
    printf("2^64 = %.0Lf (long double; exceeds uint64_t)\n", 0x1p64L);
}

#ifdef STANDALONE
int main(void)
{
    show_types();
    return 0;
}
#endif
