/* Detect two buttons pressed together or within a short window of each other. */
#include "common.h"

struct PadSlot { s32 index; u8 pad[0xEC]; };
struct PadState { u32 held, pressed; u8 pad[0x10]; };

struct ButtonPair {
    s32 player;
    s32 first, second;
    s32 window;
    s32 timer;
    u8 done;
    u8 seen;
};

extern "C" {
extern PadSlot D_00649730[];
extern PadState D_006496F8[];

static inline s32 Held(s32 pl, s32 b) { return (D_006496F8[D_00649730[pl].index].held & (1 << b)) != 0; }
static inline s32 Pressed(s32 pl, s32 b) { return (D_006496F8[D_00649730[pl].index].pressed & (1 << b)) != 0; }

void func_0026F7DC(ButtonPair *self)
{
    s32 p1 = Pressed(self->player, self->first);
    s32 h1 = Held(self->player, self->first);
    s32 p2 = Pressed(self->player, self->second);
    s32 h2 = Held(self->player, self->second);
    if (self->timer == 0) {
        s32 now = p1 | (p2 << 1);
        if (now) {
            self->seen = now;
            self->timer = self->window;
        }
    } else if (--self->timer == 0) {
        self->timer = 0;
        self->done = 0;
    }
    if (self->timer != 0) {
        s32 u1 = !h1;
        s32 u2 = !h2;
        u2 = (self->seen & 2) ? u2 : 0;
        u1 = (self->seen & 1) ? u1 : 0;
        self->seen = (p1 | self->seen) | (u1 | ((p2 | u2) << 1));
        if (self->seen == 3)
            self->done = 1;
    }
}
}
