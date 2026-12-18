#include "common.h"

/* Field names follow the three timer states. */
extern f32 D_00635488;
typedef struct { s32 pad[4]; s32 mode; f32 value, timer, delay; } State;

void func_0017DED0(State *p)
{
    f32 t1, t2, t3;
    switch (p->mode) {
    /* matching device: keep the idle state explicit in the switch. */
    case 0:
        break;
    case 1:
        t1 = p->timer -= D_00635488;
        if (t1 < 0.0f) {
            p->mode = 2;
        } else {
            t1 = 1.0f - t1;
            p->value = t1 * t1;
        }
        break;
    case 2:
        t2 = p->delay -= D_00635488;
        if (t2 < 0.0f) {
            p->mode = 3;
            p->timer = 1.0f;
        }
        break;
    case 3:
        t3 = p->timer -= D_00635488;
        if (t3 < 0.0f) {
            p->value = 0.0f;
            p->mode = 0;
        } else {
            p->value = t3 * t3;
        }
        break;
    }
}
