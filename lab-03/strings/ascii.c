#include <stdio.h>
#include <string.h>

int main(void)
{
    char text[] = "Hello";
    printf("%s: sizeof=%zu, strlen=%zu\n", text, sizeof text, strlen(text));
    puts("Index  Symbol  Decimal  Hex");
    for (size_t index = 0; index < sizeof text; ++index) {
        unsigned int byte = (unsigned char)text[index];
        char symbol[] = {(char)byte, '\0'};
        printf("%5zu  %-6s  %7u  %02X\n", index, byte ? symbol : "\\0", byte, byte);
    }
    return 0;
}
