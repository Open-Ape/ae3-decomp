#include "common.h"

#include <stdarg.h>
s32 vsnprintf(char *, u32, const char *, va_list);
void func_00358F18(s32, const char *);

extern s32 D_00697D28;

/* printf-style message to the log window */
void func_003591B0(const char *fmt, ...)
{
    char text[0x800];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(text, 0x800, fmt, ap);
    va_end(ap);
    func_00358F18(D_00697D28, text);
}

