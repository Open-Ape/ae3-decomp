#include "common.h"

#include <stdarg.h>
s32 vsnprintf(char *, u32, const char *, va_list);
void RemoteConsole_addLogText(s32, const char *);

extern s32 D_00697D28;

/* printf-style message to the log window */
void remoteConsole_printf(const char *fmt, ...)
{
    char text[0x800];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(text, 0x800, fmt, ap);
    va_end(ap);
    RemoteConsole_addLogText(D_00697D28, text);
}

