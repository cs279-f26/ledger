CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

all: ledger

ledger: src/main.c src/entry.c src/entry.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/entry.c $(LDFLAGS)

test: ledger
	sh tests/run.sh ./ledger

clean:
	rm -f ledger

.PHONY: all test clean
