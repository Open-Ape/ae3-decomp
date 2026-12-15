#include "common.h"

typedef struct { u8 pad[0x58]; u64 m58; } A;
typedef struct { u8 pad[0x20]; u64 m20; u8 pad2[8]; u8 b30; } B;
typedef struct { u8 pad[0x18]; A *a; B *b; } S;

s32 func_00275F00(S *p, u8 x, u8 y) {
    if (x) {
        if (y) {
            return (p->a->m58 & p->b->m20) && p->b->b30;
        }
        return (p->a->m58 & p->b->m20) != 0;
    }
    if (y) {
        return p->b->b30 != 0;
    }
    return 0;
}
