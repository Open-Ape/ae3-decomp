#include "common.h"

/* Sg2 fatal error: prints the Sg2 prefix and the message, then stops at a break (same as func_00403B00;
 * __builtin_trap gives teq, so the break 0 is written as one instruction). */
extern char D_00727A80[];
s32 func_0042B6C0(const char *s);
s32 printf(const char *fmt, ...);

void func_004030B0(const char *msg) {
    func_0042B6C0(D_00727A80);
    printf(msg);
    __asm__ volatile("break 0");
}
