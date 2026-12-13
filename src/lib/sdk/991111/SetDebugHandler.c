#include "common.h"

typedef void (*DebugHandler)(void);
extern DebugHandler debugHandlers[] __asm__("D_006A1B78");
extern void debugEntry(void) __asm__("D_0043FA80");
void func_00435790(int exception, DebugHandler);
void func_004357A0(int exception, DebugHandler);
DebugHandler SetDebugHandler(unsigned exception, DebugHandler handler)
{
    DebugHandler previous;
    if (exception - 1 >= 13) return (DebugHandler)-1;
    previous = debugHandlers[exception];
    debugHandlers[exception] = handler;
    if (exception - 1 < 3) func_00435790(exception, debugEntry);
    else func_004357A0(exception, debugEntry);
    return previous;
}
