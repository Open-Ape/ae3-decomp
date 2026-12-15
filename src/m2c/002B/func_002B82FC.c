#include "common.h"

typedef struct { u8 pad[0x17C]; s32 f17C; } S;
s32 func_002B5BF4(S *, s32);
s32 func_002B5C08(S *, s32);

s32 func_002B82FC(S *p) {
    s32 n = p->f17C;
    n = func_002B5BF4(p, n);
    n += func_002B5C08(p, n);
    if (n >= 8) {
        n -= 7;
    }
    return n;
}
