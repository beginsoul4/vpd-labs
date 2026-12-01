.DEFAULT_GOAL := all

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -O0
TARGET = vpd_lab2
OBJDIR = build/make
SOURCES = main.c device.c timer.c types.c experiments/arrays.c
OBJECTS = $(SOURCES:%.c=$(OBJDIR)/%.o)

.PHONY: all run debug release experiments clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJDIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(VALUES)

debug: all

release: build/release/$(TARGET)

build/release/$(TARGET): $(SOURCES) device.h timer.h demos.h
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -std=c17 -Wall -Wextra -Wpedantic -O2 $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

EXAMPLES = ascii io operators macros foreach
EXAMPLE_BINS = $(EXAMPLES:%=build/experiments/%)

experiments: $(EXAMPLE_BINS) build/experiments/types build/experiments/arrays build/experiments/foreach_cpp build/experiments/macros_debug

build/experiments/%: experiments/%.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

build/experiments/types: types.c demos.h
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DSTANDALONE $< -o $@

build/experiments/arrays: experiments/arrays.c demos.h
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DSTANDALONE $< -o $@

build/experiments/foreach_cpp: foreach.cpp
	mkdir -p $(@D)
	g++ -std=c++11 -Wall -Wextra -Wpedantic $< -o $@

build/experiments/macros_debug: experiments/macros.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DDEBUG $< -o $@

clean:
	$(RM) -r $(OBJDIR) build/release build/experiments $(TARGET)

-include $(OBJECTS:.o=.d)
