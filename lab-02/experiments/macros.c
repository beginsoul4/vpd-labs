#include <stdio.h>

#define BUFFER_SIZE 304
#define BAD_SQUARE(x) x * x
#define GOOD_SQUARE(x) ((x) * (x))
#define STRINGIFY(x) #x
#define CONCAT(a, b) a##b

#ifdef DEBUG
#define DEBUG_LOG(message) fprintf(stderr, "DEBUG: %s\n", message)
#else
#define DEBUG_LOG(message) ((void)0)
#endif

int main(void)
{
    const size_t buffer_size = 304;
    int CONCAT(item, 304) = BUFFER_SIZE;

    printf("const=%zu macro=%d\n", buffer_size, BUFFER_SIZE);
    printf("BAD_SQUARE(2 + 3)=%d\n", BAD_SQUARE(2 + 3));
    printf("GOOD_SQUARE(2 + 3)=%d\n", GOOD_SQUARE(2 + 3));
    printf("stringify=%s token pasting=%d\n", STRINGIFY(MAI304), item304);
    DEBUG_LOG("macro enabled");
    return 0;
}
