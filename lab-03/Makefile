CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8
STRING_DEMOS = ascii utf8 types identifiers
STRING_BINS = $(addprefix build/,$(STRING_DEMOS))

.PHONY: all strings regex

all: strings regex

strings: $(STRING_BINS)
	@set -e; for demo in $(STRING_DEMOS); do printf '\n=== %s ===\n' "$$demo"; ./build/$$demo; done
	@printf '\n=== encoding.py ===\n'
	@python3 strings/encoding.py
	@printf '\n=== base64_demo.py ===\n'
	@python3 strings/base64_demo.py

regex: build/generator
	./build/generator > regex/VPD_Lab3.txt
	python3 regex/regex.py --control "$$(./build/generator --control)"

build:
	mkdir -p $@

$(STRING_BINS): build/%: strings/%.c | build
	$(CC) $(CFLAGS) $< -o $@

build/generator: regex/generator.c | build
	$(CC) $(CFLAGS) $< -o $@
