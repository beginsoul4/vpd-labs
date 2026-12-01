#include <stdio.h>
#include <string.h>

static void show_bytes(const char *text, size_t array_size)
{
    size_t bytes = strlen(text);
    printf("%s\tstrlen=%zu\tsizeof=%zu\thex:", text, bytes, array_size);
    for (size_t index = 0; index < bytes; ++index) {
        printf(" %02X", (unsigned int)(unsigned char)text[index]);
    }
    putchar('\n');
}

int main(void)
{
    const char english[] = "Hello";
    const char russian[] = "Привет";
    const char hedgehog[] = "ёж";
    const char university[] = "大学";
    const char emoji[] = "😳";

    show_bytes(english, sizeof english);
    show_bytes(russian, sizeof russian);
    show_bytes(hedgehog, sizeof hedgehog);
    show_bytes(university, sizeof university);
    show_bytes(emoji, sizeof emoji);
    return 0;
}
