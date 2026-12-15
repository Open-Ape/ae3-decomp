#include "common.h"

typedef struct { u8 b[0x10]; } E;
typedef struct { u8 pad[0x59]; u8 b59; u8 pad2[0xD6]; E *h130; } S;
s32 func_0023CE90(S *, s32);
s32 func_0023B3E8(E *, s32);

s32 func_0023CEF8(S *p, s32 i) {
    if (p->b59 == 0) {
        return 0;
    }
    if (i == 0) {
        return func_0023CE90(p, i);
    } else {
        s32 r = func_0023CE90(p, i);
        return func_0023B3E8(&p->h130[i - 1], r);
    }
}
