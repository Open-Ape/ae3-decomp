#include "common.h"

typedef struct NameBuf NameBuf;

u8 func_001DA194(void *unused, NameBuf *dst, const u8 *src);

u8 func_001DA114(u8 *self, const u8 *src)
{
    return func_001DA194(self, (NameBuf *)(self + 0x2A4), src);
}
