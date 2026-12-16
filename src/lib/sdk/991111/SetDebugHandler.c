#include "common.h"

typedef void (*DebugHandler)(void);
extern DebugHandler debugHandlers[] __asm__("D_006A1B78");
extern void func_0043F980(void);

/* The debug entry is 0x100 bytes into the exception vector in both releases. */
#define DEBUG_ENTRY ((DebugHandler)((char *)func_0043F980 + 0x100))

void func_00435790(int exception, DebugHandler);
void func_004357A0(int exception, DebugHandler);
DebugHandler SetDebugHandler(unsigned exception, DebugHandler handler)
{
    DebugHandler previous;
    if (exception - 1 >= 13) return (DebugHandler)-1;
    previous = debugHandlers[exception];
    debugHandlers[exception] = handler;
    if (exception - 1 < 3) func_00435790(exception, DEBUG_ENTRY);
    else func_004357A0(exception, DEBUG_ENTRY);
    return previous;
}
