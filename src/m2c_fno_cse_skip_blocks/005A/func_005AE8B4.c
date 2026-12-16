/* matching device: -fno-cse-skip-blocks preserves the instruction order and register allocation. */
#include "common.h"

typedef struct Motion { u8 pad0[0x20]; f32 x; f32 y; } Motion;
typedef struct Body {
    u8 pad0[4];
    Motion *motion;
    u8 pad8[0x840 - 8];
    s32 state;
} Body;
typedef struct Obj { u8 pad0[0x20]; Body *body; } Obj;

extern f32 D_00649920;
int func_00350988(void);
s32 func_00326194(Body *, s32, s32, f32);
void func_0035127C(Obj *, s32);
void func_00344D30(Body *);
void func_00342690(s32);

void func_005AE8B4(Obj *p)
{
    f32 t = D_00649920;
    Body *b = p->body;
    s32 mode = 0;
    if (0.0f < t) {
        mode = func_00350988();
    }
    func_0035127C(p, func_00326194(b, mode, 0, t));
    b->state = 14;
    f32 zero = 0.0f;
    b->motion->x = zero;
    b->motion->y = zero;
    func_00344D30(b);
    func_00342690((s32)b);
}
