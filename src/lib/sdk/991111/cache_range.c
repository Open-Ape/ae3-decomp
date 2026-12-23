#include "common.h"

extern void _sceSDC(u32 first, u32 last);
extern void _sceIDC(u32 first, u32 last);

void iSyncDCache(u32 first, u32 last)
{
    _sceSDC(first & ~63U, last & ~63U);
}

void iInvalidDCache(u32 first, u32 last)
{
    _sceIDC(first & ~63U, last & ~63U);
}
