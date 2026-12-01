#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { RANDOM_DIGITS = 100000, SEED = 19 };
static const char full_name[] = "Pavel Panaitov Ilyich";

static void write_control(void)
{
    for (const char *letter = full_name; *letter != '\0'; ++letter) {
        printf("%u", (unsigned int)(unsigned char)*letter);
    }
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--control") == 0) {
        write_control();
        return fflush(stdout) == EOF ? EXIT_FAILURE : EXIT_SUCCESS;
    }
    if (argc != 1) {
        fprintf(stderr, "Usage: %s [--control]\n", argv[0]);
        return EXIT_FAILURE;
    }

    srand(SEED);
    write_control();
    for (size_t index = 0; index < RANDOM_DIGITS; ++index) {
        if (index == RANDOM_DIGITS / 2) write_control();
        putchar('0' + rand() % 10);
    }
    write_control();
    return fflush(stdout) == EOF || ferror(stdout) ? EXIT_FAILURE : EXIT_SUCCESS;
}
