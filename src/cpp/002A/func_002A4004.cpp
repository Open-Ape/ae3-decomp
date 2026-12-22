#include "common.h"

struct Name { u128 a, b; };

/* The transitions use adjacent state and count fields at 0x188 and 0x18c. */
struct State {
    u8 pad0[0x78];
    f32 x78, x7c, x80, x84;
    u8 pad88[0x100];
    s32 state, count;
};

extern "C" {
extern Name D_006F50D0;
void func_002A36FC(State *, s32);
void func_00362178(const Name &);
}

extern "C" void func_002A4004(State *p)
{
    s32 prev = p->state;
    if (prev == 1)
        goto down;
    if (prev == 3) {
        p->state = 1;
#ifdef VERSION_SCPS_15096
        if (p->count >= 6)
            p->count = 6;
#else
        if (p->count >= 7)
            p->count = 6;
        else
            p->count += 1;
#endif
    } else if (prev == 0) {
down:
        p->state = 2;
#ifdef VERSION_SCPS_15096
        if (p->count >= 5)
            p->count = 5;
#else
        if (p->count >= 6)
            p->count = 5;
        else
            p->count -= 1;
#endif
    }

    if (prev != p->state) {
        p->x80 = 3.0f;
        p->x84 = 0.56f;
        p->x78 = 1.0f;
        func_002A36FC(p, 0);
        func_00362178(Name(D_006F50D0));
    }
}
