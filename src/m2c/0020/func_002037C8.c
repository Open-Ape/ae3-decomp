#include "common.h"

typedef struct { u8 pad[4]; s32 state; u8 pad2[0x28]; s32 h30; u8 b34; } S;
extern u8 D_006354FB;
extern S *D_006477E8;
void func_00362C94(s32);

void func_002037C8(void) {
    S *s;
    if (D_006354FB != 0) {
        return;
    }
    s = D_006477E8;
    if (s->state != 2) {
        return;
    }
    if (s->b34 == 0) {
        func_00362C94(s->h30);
        s->b34 = 1;
    }
    D_006477E8->state = 1;
}
