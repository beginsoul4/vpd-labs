#ifndef DEVICE_H
#define DEVICE_H

#include <stdint.h>

extern unsigned long global_runs;

void device_tick(void);
unsigned long device_internal_calls(void);
void print_binary8(uint8_t value);
void show_register(void);

#endif
