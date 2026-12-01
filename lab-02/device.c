#include "device.h"

#include <stdio.h>

enum RegisterBit {
    REG_POWER = 1u << 0,
    REG_READY = 1u << 1,
    REG_ERROR = 1u << 2,
    REG_TX = 1u << 3,
    REG_RX = 1u << 4
};

unsigned long global_runs = 0;
static unsigned long internal = 0;

void device_tick(void)
{
    static unsigned long calls = 0;
    ++global_runs;
    internal = ++calls;
}

unsigned long device_internal_calls(void)
{
    return internal;
}

void print_binary8(uint8_t value)
{
    for (int bit = 7; bit >= 0; --bit) {
        putchar((value & (1u << bit)) ? '1' : '0');
    }
}

static void print_register(const char *action, uint8_t reg)
{
    printf("%-16s dec=%u hex=0x%02X bin=", action, (unsigned)reg, (unsigned)reg);
    print_binary8(reg);
    putchar('\n');
}

void show_register(void)
{
    uint8_t reg = 0;
    unsigned bit = 2;
    const uint8_t mask = (uint8_t)(1u << bit);

    print_register("reset", reg);
    reg |= REG_POWER | REG_READY | mask;
    print_register("set POWER/READY/ERROR", reg);
    reg &= (uint8_t)~REG_ERROR;
    print_register("clear ERROR", reg);
    reg ^= REG_TX | REG_RX;
    print_register("toggle TX/RX", reg);
    printf("test READY: %s\n", (reg & REG_READY) != 0 ? "yes" : "no");
}
