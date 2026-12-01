#ifndef TIMER_H
#define TIMER_H

#include <time.h>

struct Timer {
    time_t wall;
    clock_t cpu;
    double high_resolution;
};

int timer_read(struct Timer *timer);
void timer_print(const struct Timer *start, const struct Timer *end);

#endif
