#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

static void show_arrays(void)
{
    char letters[] = {'H', 'e', 'l', 'l', 'o'};
    short shorts[] = {'H', 'e', 'l', 'l', 'o'};
    int integers[] = {'H', 'e', 'l', 'l', 'o'};
    unsigned long long wide[] = {'H', 'e', 'l', 'l', 'o'};

    for (size_t index = 0; index < sizeof letters; ++index) putchar((unsigned char)letters[index]);
    printf(" with char: %zu bytes\n", sizeof letters);
    for (size_t index = 0; index < sizeof shorts / sizeof shorts[0]; ++index) putchar((unsigned char)shorts[index]);
    printf(" with short: %zu bytes\n", sizeof shorts);
    for (size_t index = 0; index < sizeof integers / sizeof integers[0]; ++index) putchar((unsigned char)integers[index]);
    printf(" with int: %zu bytes\n", sizeof integers);
    for (size_t index = 0; index < sizeof wide / sizeof wide[0]; ++index) putchar((unsigned char)wide[index]);
    printf(" with unsigned long long: %zu bytes\n", sizeof wide);
}

static void show_integer_widths(void)
{
    printf("CHAR_BIT=%d\n", CHAR_BIT);
    printf("int/long/long long: %zu/%zu/%zu bytes\n", sizeof(int), sizeof(long), sizeof(long long));
#ifdef UINT8_MAX
    printf("uint8_t: %zu bytes\n", sizeof(uint8_t));
#endif
#ifdef UINT16_MAX
    printf("uint16_t: %zu bytes\n", sizeof(uint16_t));
#endif
#ifdef UINT32_MAX
    printf("uint32_t: %zu bytes\n", sizeof(uint32_t));
#endif
#ifdef UINT64_MAX
    printf("uint64_t: %zu bytes\n", sizeof(uint64_t));
#endif
    printf("uint_least32_t: %zu bytes\n", sizeof(uint_least32_t));
    printf("uint_fast32_t: %zu bytes\n", sizeof(uint_fast32_t));
}

static void show_wide_strings(void)
{
    const wchar_t hello[] = L"Hello";
    const wchar_t privet[] = L"Привет";
    printf("sizeof(wchar_t)=%zu\n", sizeof(wchar_t));
    printf("Hello: sizeof=%zu, wcslen=%zu\n", sizeof hello, wcslen(hello));
    printf("Привет: sizeof=%zu, wcslen=%zu\n", sizeof privet, wcslen(privet));
}

int main(void)
{
    show_arrays();
    show_integer_widths();
    show_wide_strings();
    return 0;
}
