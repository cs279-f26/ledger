#include <stdio.h>
#include <string.h>

#include "entry.h"

int main(int argc, char **argv)
{
    struct ledger l;
    char line[MAX_LINE];

    memset(&l, 0, sizeof l);
    l.clerk = "clerk";
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--clerk") == 0 && i + 1 < argc)
            l.clerk = argv[++i];
        else if (strcmp(argv[i], "--supervisor") == 0)
            l.supervisor = 1;
        else {
            fputs("usage: ledger [--clerk <name>] [--supervisor]\n", stderr);
            return 2;
        }
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    printf("ledger ready (%s)\n", l.clerk);
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!ledger_command(&l, line, stdout))
            break;
    }
    return 0;
}
