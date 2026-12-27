#include "common.h"

extern char D_006CCA10[];
extern char D_006CCA18[];
extern char D_006CCA28[];
extern char D_006CCA38[];

s32 sprintf(char *, const char *, ...);

/* Writes a number of free bytes with commas between the thousands, followed by its percentage of the total. */
void debug_formatFreeMemory(char *out, s64 total, s64 cur)
{
    char buf[32];
    s64 ms = cur % 1000;
    s64 sec = (cur / 1000) % 1000;
    s64 mil = cur / 1000000;

    if (sec != 0) {
        if (mil != 0) {
            sprintf(buf, D_006CCA18, mil, sec, ms);
        } else {
            sprintf(buf, D_006CCA38, sec, ms);
        }
    } else {
        sprintf(buf, D_006CCA10, ms);
    }
    sprintf(out, D_006CCA28, buf, (cur * 100) / total);
}
