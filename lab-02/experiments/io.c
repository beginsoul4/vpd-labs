#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int number = 304;
    unsigned value = (unsigned)number;
    printf("decimal=%d unsigned=%u octal=%o hex=%x/%X\n", number, value, value, value, value);
    printf("char=%c string=%s double=%f address=%p size=%zu\n",
           'C', "MAI304", 3.04, (void *)&number, sizeof(number));
    printf("AAA\tBBB\n");
    printf("first\rSECOND\n");
    printf("%s\n", "one\0two");
    printf("quote: \"C\" and slash: \\\n");

    unsigned unsigned_number;
    double real;
    puts("Enter int, unsigned int and double:");
    if (scanf("%d", &number) != 1) {
        fputs("Invalid int input\n", stderr);
        return EXIT_FAILURE;
    }
    if (scanf("%u", &unsigned_number) != 1) {
        fputs("Invalid unsigned int input\n", stderr);
        return EXIT_FAILURE;
    }
    if (scanf("%lf", &real) != 1) {
        fputs("Invalid double input\n", stderr);
        return EXIT_FAILURE;
    }

    printf("int=%d unsigned=%u double=%.3f\n", number, unsigned_number, real);
    return EXIT_SUCCESS;
}
