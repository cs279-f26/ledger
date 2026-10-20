#ifndef LEDGER_ENTRY_H
#define LEDGER_ENTRY_H

#include <stdio.h>

#define MAX_CLERK 32
#define MAX_MEMO 48
#define RECEIPT_LEN 64
#define MAX_ENTRIES 64
#define MAX_LINE 256

/* One ledger entry. `approved` is set only by APPROVE, by a supervisor. */
struct entry {
    long cents;
    char receipt[RECEIPT_LEN];
    int approved;
    int paid;
};

struct ledger {
    const char *clerk;
    int supervisor;
    int nentries;
    struct entry entries[MAX_ENTRIES];
};

/* Fills in one entry from a clerk's FILE command. Returns 0, or -1 on bad input. */
int entry_fill(struct entry *e, const char *clerk, long cents, const char *memo);
/* Executes one command line; returns 0 when the session should end. */
int ledger_command(struct ledger *l, const char *line, FILE *out);

#endif
