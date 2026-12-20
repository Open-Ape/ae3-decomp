#include "common.h"

/* Inferred from the two pairs of limit checks and the three-byte table stride. */
struct State {
    s32 field0, count;
    u8 pad8[12];
    f32 field14, field18;
    u8 pad1C[0x34];
    s32 mode;
    u8 pad54[0x34];
    s32 x, y, field90, maxX, maxY;
};

struct Entry { s8 kind, param, chance; };
struct Out { s32 field0, selection; };

extern "C" {
extern State D_00649910;
extern const Entry D_006E5628[];
extern u8 D_00698E48[];
s32 func_0036F508(void *, s32, s32);
s32 func_0026FCB8(State *);

void func_002221F4(Out *out)
{
    State *s = &D_00649910;
    for (int i = 0; i < 15; ++i) {
        const Entry *e = &D_006E5628[i];
        switch (e->kind) {
        case 1:
            if (!func_0026FCB8(s) || s->field14 >= s->field18)
                continue;
            break;
        case 2:
            if (s->count >= 99)
                continue;
            break;
        case 3:
        case 4:
            if (s->mode != 2)
                continue;
            if (e->kind == 3 ? s->x >= s->maxX : s->y >= s->maxY)
                continue;
            break;
        }
        if (func_0036F508(D_00698E48, 0, 100) < e->chance) {
            out->selection = i;
            return;
        }
    }
    out->selection = 0;
}
}
