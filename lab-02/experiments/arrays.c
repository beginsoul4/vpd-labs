#include "../demos.h"

#include <stdio.h>

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))
#define SHOW_ARRAY(array) printf("%s: array=%zu, element=%zu, count=%zu\n", \
                                 #array, sizeof(array), sizeof((array)[0]), COUNT(array))

void show_arrays(void)
{
    char chars[304] = {0};
    int integers[25] = {0};
    double reals[25] = {0};

    printf("After zero initialization: char=%d int=%d double=%.1f\n",
           (int)chars[0], integers[0], reals[0]);
    SHOW_ARRAY(chars);
    SHOW_ARRAY(integers);
    SHOW_ARRAY(reals);

    char (*whole_array)[304] = &chars;
    printf("sizeof(*whole_array) = %zu\n", sizeof(*whole_array));

    for (size_t i = 0; i < COUNT(chars); ++i) {
        chars[i] = "0123456789"[i % 10];
        printf("%c%c", chars[i], ((i + 1) % 10 == 0 || i + 1 == COUNT(chars)) ? '\n' : ' ');
    }
    for (size_t i = 0; i < COUNT(integers); ++i) {
        integers[i] = (int)i * (int)i;
        printf("integers[%zu] = %d\n", i, integers[i]);
    }
    for (size_t i = 0; i < COUNT(reals); ++i) {
        reals[i] = (double)i / 2.0;
        printf("reals[%zu] = %.1f\n", i, reals[i]);
    }
}

#ifdef STANDALONE
int main(void)
{
    show_arrays();
    return 0;
}
#endif
