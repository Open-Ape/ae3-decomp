#include "common.h"

typedef struct { u8 pad[0x2C]; s32 h2C; u8 pad2[0xA]; u8 b3A; } S;
void func_0010CC1C(S *, s32);

void func_0010C948(S *p) {
    if (p->h2C != 0 || p->b3A != 0) {
        func_0010CC1C(p, p->h2C);
    }
}
