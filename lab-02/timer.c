#include "timer.h"

#include <stdio.h>
#include <sys/time.h>

int timer_read(struct Timer *timer)
{
    struct timeval current;
    timer->wall = time(NULL);
    timer->cpu = clock();
    if (timer->wall == (time_t)-1 || timer->cpu == (clock_t)-1 ||
        gettimeofday(&current, NULL) != 0) {
        return 0;
    }
    timer->high_resolution = (double)current.tv_sec + (double)current.tv_usec / 1000000.0;
    return 1;
}

void timer_print(const struct Timer *start, const struct Timer *end)
{
    printf("time/difftime: %.0f s\n", difftime(end->wall, start->wall));
    printf("clock: %.6f s (CLOCKS_PER_SEC=%ld)\n",
           ((double)end->cpu - (double)start->cpu) / CLOCKS_PER_SEC, (long)CLOCKS_PER_SEC);
    printf("gettimeofday: %.6f s\n", end->high_resolution - start->high_resolution);
}
