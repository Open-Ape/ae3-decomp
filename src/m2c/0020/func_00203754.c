#include "common.h"

typedef struct { u8 pad[4]; s32 state; u8 pad2[0x28]; s32 h30; u8 b34; } S;
extern u8 D_006354FB;
extern S *D_006477E8;
void func_00362D14(s32, s32);

void func_00203754(void) {
    S *s;
    if (D_006354FB != 0) {
        return;
    }
    s = D_006477E8;
    if (s->state != 1) {
        return;
    }
    if (s->b34 != 0) {
        func_00362D14(s->h30, 0);
        s->b34 = 0;
    }
    D_006477E8->state = 2;
}
