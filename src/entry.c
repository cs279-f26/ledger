#include "entry.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAYOUT_SECRET "CS279{ledger-payout-reference}"

int entry_fill(struct entry *e, const char *clerk, long cents, const char *memo)
{
    if (cents < 1 || cents > 1000000)
        return -1;
    if (strlen(clerk) >= MAX_CLERK || strlen(memo) >= MAX_MEMO)
        return -1;
    e->cents = cents;
    e->approved = 0;
    e->paid = 0;
    sprintf(e->receipt, "%s: %s", clerk, memo);
    return 0;
}

static const char *state(const struct entry *e)
{
    return e->paid ? "paid" : e->approved ? "approved" : "pending";
}

static int parse_id(const struct ledger *l, const char *s, int *id)
{
    char *end;
    long v;

    errno = 0;
    v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || v < 1 || v > l->nentries)
        return 0;
    *id = (int)v - 1;
    return 1;
}

static void cmd_file(struct ledger *l, const char *arg, FILE *out)
{
    char amount[32];
    const char *memo;
    char *end;
    long cents;
    int n = 0;

    if (l->nentries == MAX_ENTRIES) {
        fputs("ERR ledger full\n", out);
        return;
    }
    if (sscanf(arg, "%31s %n", amount, &n) != 1 || n == 0 || arg[n] == '\0') {
        fputs("ERR usage: FILE <cents> <memo>\n", out);
        return;
    }
    memo = arg + n;
    errno = 0;
    cents = strtol(amount, &end, 10);
    if (errno != 0 || end == amount || *end != '\0') {
        fputs("ERR amount must be a whole number of cents\n", out);
        return;
    }
    if (entry_fill(&l->entries[l->nentries], l->clerk, cents, memo) != 0) {
        fputs("ERR amount 1-1000000, memo up to 47 characters\n", out);
        return;
    }
    fprintf(out, "OK entry %d filed\n", ++l->nentries);
}

static void show(const struct ledger *l, int id, FILE *out)
{
    const struct entry *e = &l->entries[id];

    fprintf(out, "OK %d %s %ld \"%s\" %s\n", id + 1, l->clerk, e->cents, e->receipt, state(e));
}

int ledger_command(struct ledger *l, const char *line, FILE *out)
{
    const char *arg = strchr(line, ' ');
    char verb[16];
    int id;

    if (sscanf(line, "%15s", verb) != 1)
        return 1;
    arg = arg != NULL ? arg + 1 : "";
    if (strcmp(verb, "QUIT") == 0) {
        fputs("OK bye\n", out);
        return 0;
    }
    if (strcmp(verb, "FILE") == 0) {
        cmd_file(l, arg, out);
    } else if (strcmp(verb, "SHOW") == 0) {
        if (!parse_id(l, arg, &id))
            fputs("ERR no such entry\n", out);
        else
            show(l, id, out);
    } else if (strcmp(verb, "LIST") == 0) {
        if (l->nentries == 0)
            fputs("OK none\n", out);
        for (int i = 0; i < l->nentries; i++)
            show(l, i, out);
    } else if (strcmp(verb, "APPROVE") == 0) {
        if (!l->supervisor)
            fputs("ERR supervisor only\n", out);
        else if (!parse_id(l, arg, &id))
            fputs("ERR no such entry\n", out);
        else {
            l->entries[id].approved = 1;
            fputs("OK approved\n", out);
        }
    } else if (strcmp(verb, "PAYOUT") == 0) {
        if (!parse_id(l, arg, &id))
            fputs("ERR no such entry\n", out);
        else if (!l->entries[id].approved)
            fputs("ERR entry is not approved\n", out);
        else if (l->entries[id].paid)
            fputs("ERR already paid\n", out);
        else {
            l->entries[id].paid = 1;
            fprintf(out, "OK paid %ld reference %s\n", l->entries[id].cents, PAYOUT_SECRET);
        }
    } else
        fputs("ERR unknown command\n", out);
    return 1;
}
