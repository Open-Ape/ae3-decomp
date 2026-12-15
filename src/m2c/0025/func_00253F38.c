#include "common.h"

typedef struct { u8 pad[0x30]; f32 x; f32 y; } Q_253F38;
typedef struct { Q_253F38 *q; } S_253F38;

extern s32 D_00649DC4;

void func_00253F38(S_253F38 *p, s32 x, s32 y) {
    Q_253F38 *q = p->q;
    q->x = (f32)(x + 0x700);
    s32 c = 0x800 - D_00649DC4 / 2;
    q->y = (f32)(c + y);
}
