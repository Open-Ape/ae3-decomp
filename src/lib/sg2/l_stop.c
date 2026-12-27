#include "common.h"

/* Sg2 fatal error: prints the Sg2 prefix and the message, then stops at a break (same as sg2_fatalError;
 * __builtin_trap gives teq, so the break 0 is written as one instruction). */
extern char D_00727A80[];
s32 puts(const char *s);
s32 printf(const char *fmt, ...);

void l_stop(const char *msg) {
    puts(D_00727A80);
    printf(msg);
    __asm__ volatile("break 0");
}
