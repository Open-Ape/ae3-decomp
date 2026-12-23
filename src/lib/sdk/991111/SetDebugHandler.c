#include "common.h"

typedef void (*DebugHandler)(void);
extern DebugHandler debugHandlers[] __asm__("D_006A1B78");
void _kDebugException(void); /* src/asm/exception_handlers.S */

void SetVTLBRefillHandler(int exception, DebugHandler);
void SetVCommonHandler(int exception, DebugHandler);
DebugHandler SetDebugHandler(unsigned exception, DebugHandler handler)
{
    DebugHandler previous;
    if (exception - 1 >= 13) return (DebugHandler)-1;
    previous = debugHandlers[exception];
    debugHandlers[exception] = handler;
    if (exception - 1 < 3) SetVTLBRefillHandler(exception, _kDebugException);
    else SetVCommonHandler(exception, _kDebugException);
    return previous;
}
