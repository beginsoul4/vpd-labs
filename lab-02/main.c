#include "demos.h"
#include "device.h"
#include "timer.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum LabStage {
    STAGE_FOR,
    STAGE_WHILE,
    STAGE_DO_WHILE,
    STAGE_DONE
};

enum LabFlag {
    FLAG_TYPES  = 1u << 0,
    FLAG_ARRAYS = 1u << 1,
    FLAG_BITS   = 1u << 2,
    FLAG_FOR    = 1u << 3,
    FLAG_WHILE  = 1u << 4,
    FLAG_DO     = 1u << 5
};

static const uint64_t default_count = UINT64_C(240000000);

static void print_progress(const char *stage, unsigned percent)
{
    const unsigned width = 30;
    const unsigned filled = percent * width / 100;
    printf("\r%-12s [", stage);
    for (unsigned i = 0; i < width; ++i) {
        putchar(i < filled ? '#' : '-');
    }
    printf("] %3u%%", percent);
    if (percent == 100) {
        putchar('\n');
    }
    fflush(stdout);
}

static inline uint64_t mix(uint64_t value, uint64_t index)
{
    value += index + UINT64_C(0x9e3779b97f4a7c15);
    value ^= value >> 30;
    value *= UINT64_C(0xbf58476d1ce4e5b9);
    value ^= value >> 27;
    value *= UINT64_C(0x94d049bb133111eb);
    return value ^ (value >> 31);
}

static uint64_t run_workload(uint64_t count, unsigned *completed)
{
    const char *const names[] = {"for", "while", "do...while"};
    const uint64_t step = count / 100;
    uint64_t checksum = 304;

    enum LabStage stage = STAGE_FOR;
    while (stage != STAGE_DONE) {
        const char *name = names[stage];
        uint64_t next = step;
        unsigned percent = 0;
        uint64_t i = 0;

        print_progress(name, 0);
        switch (stage) {
        case STAGE_FOR:
            for (i = 0; i < count; ++i) {
                checksum = mix(checksum, i);
                if (i + 1 == next && ++percent < 100) {
                    print_progress(name, percent);
                    next += step;
                }
            }
            *completed |= FLAG_FOR;
            stage = STAGE_WHILE;
            break;
        case STAGE_WHILE:
            while (i < count) {
                checksum = mix(checksum, i);
                if (++i == next && ++percent < 100) {
                    print_progress(name, percent);
                    next += step;
                }
            }
            *completed |= FLAG_WHILE;
            stage = STAGE_DO_WHILE;
            break;
        case STAGE_DO_WHILE:
            do {
                checksum = mix(checksum, i);
                if (++i == next && ++percent < 100) {
                    print_progress(name, percent);
                    next += step;
                }
            } while (i < count);
            *completed |= FLAG_DO;
            stage = STAGE_DONE;
            break;
        case STAGE_DONE:
            break;
        }
        print_progress(name, 100);
        device_tick();
    }
    return checksum;
}

static int read_count(const char *argument, uint64_t *count)
{
    if (*argument == '\0' || argument[strspn(argument, "0123456789")] != '\0') {
        return 0;
    }
    errno = 0;
    uintmax_t value = strtoumax(argument, NULL, 10);
    if (errno != 0 || value < 100000 || value > UINT64_C(10000000000)) {
        return 0;
    }
    *count = (uint64_t)value;
    return 1;
}

int main(int argc, char *argv[])
{
    uint64_t count = default_count;
    const unsigned required = FLAG_TYPES | FLAG_ARRAYS | FLAG_BITS | FLAG_FOR | FLAG_WHILE | FLAG_DO;
    unsigned completed = 0;

    if (argc > 2 || (argc == 2 && !read_count(argv[1], &count))) {
        fprintf(stderr, "Usage: %s [values_per_stage: 100000..10000000000]\n", argv[0]);
        return EXIT_FAILURE;
    }

    puts("Лабораторная работа № 2 по ВПД");
    puts("Панаитов Павел Ильич, группа М3О-104БВ-26, № 19");
    puts("Среда выполнения: Linux / WSL, язык C");
    puts("===== Types =====");
    show_types();
    completed |= FLAG_TYPES;
    puts("===== Arrays =====");
    show_arrays();
    completed |= FLAG_ARRAYS;
    puts("===== Device register =====");
    show_register();
    completed |= FLAG_BITS;

    printf("===== Workload: %" PRIu64 " values per stage =====\n", count);
    struct Timer start, end;
    if (!timer_read(&start)) {
        fputs("Cannot start timers\n", stderr);
        return EXIT_FAILURE;
    }
    uint64_t checksum = run_workload(count, &completed);
    if (!timer_read(&end)) {
        fputs("Cannot stop timers\n", stderr);
        return EXIT_FAILURE;
    }

    printf("Checksum: 0x%016" PRIX64 "\n", checksum);
    printf("Completed: 0x%02X (", completed);
    print_binary8((uint8_t)completed);
    printf("), all flags: %s\n", completed == required ? "yes" : "no");
    printf("global_runs=%lu, internal_calls=%lu\n", global_runs, device_internal_calls());
    timer_print(&start, &end);
    return completed == required ? EXIT_SUCCESS : EXIT_FAILURE;
}
