#include "common.h"

/* Layout inferred from the counter tests and the panel flag lookup at 0x306. */
struct SelectionState {
    s32 field0, count;
    f32 field8;
    u8 padC[8];
    f32 field14, field18;
    u8 pad1C[0x34];
    s32 mode;
    u8 pad54[0x34];
    s32 x, y, field90, maxX, maxY;
    u8 pad9C[0x26A];
    u8 flags[];
};

/* The counter update uses three words per slot and mode zero hides it. */
struct Counter { s32 handle, mode, value; };
struct Owner { u8 pad[0x14]; s32 field14; Counter *counters; };

extern "C" {
extern SelectionState D_00649910;
s32 func_0026FCB8(u8 *);
s32 func_00222078(void *);
void func_00221E58(Counter *, s32);

void func_002236D8(Owner *self)
{
    SelectionState *s = &D_00649910;
    for (int i = 0; i < 8; ++i) {
        switch (i) {
        case 0:
        case 1:
            if (s->field8 < 100.0f)
                func_00221E58(&self->counters[i], 2);
            else
                func_00221E58(&self->counters[i], 3);
            break;
        case 2:
        case 3:
            if (!func_0026FCB8((u8 *)s)) {
disabled:
                func_00221E58(&self->counters[i], 0);
                break;
            }
            if (i == 3) {
                if (s->field18 >= 1100.0f)
                    func_00221E58(&self->counters[i], 3);
                else
                    func_00221E58(&self->counters[i], 2);
            } else {
                if (s->field14 >= s->field18)
                    func_00221E58(&self->counters[i], 3);
                else
                    func_00221E58(&self->counters[i], 2);
            }
            break;
        case 4:
            func_00221E58(&self->counters[i], s->count < 99 ? 2 : 3);
            break;
        case 5:
        case 6:
            if (s->mode != 2)
                goto disabled;
            else {
                int below = i == 6 ? s->y < s->maxY : s->x < s->maxX;
                func_00221E58(&self->counters[i], below ? 2 : 3);
            }
            break;
        case 7:
            func_00221E58(&self->counters[i], func_00222078(&self->field14) ? 2 : 3);
            break;
        }
    }
}
}
