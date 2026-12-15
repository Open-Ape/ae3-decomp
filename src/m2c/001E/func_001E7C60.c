#include "common.h"

typedef struct { u8 b[8]; } E;
typedef struct { u8 pad[0x14]; u8 *h14; } C;
typedef struct { u8 pad[0xC]; C *c; } B;
typedef struct { u8 pad[0x14]; B *b; } S;
typedef struct { u8 pad[0x24]; s32 h24; } T;
u32 func_001E7C40(S *, s32);
T *func_001E7B80(S *, s32);

E *func_001E7C60(S *p, s32 a, u32 i) {
    if (i < func_001E7C40(p, a)) {
        T *t = func_001E7B80(p, a);
        return (E *)(p->b->c->h14 + t->h24) + i;
    }
    return NULL;
}
