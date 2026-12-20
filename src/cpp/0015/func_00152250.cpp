#include "common.h"

/* The four directions each have a held flag, a timer and a repeat delay. */
struct Pad { u32 buttons, pad; f32 x, y; };
extern "C" Pad D_006496F8;

/* The indexed counter loads use a base four bytes into the controller. */
struct Part { u8 pad[0x180]; s32 ticks[4], delay[4]; };
struct Repeat {
    u8 pad[0x17D];
    bool held[4];
    s32 ticks[4];
    s32 delay[4];
};

static inline Part *part(Repeat *self) { return (Part *)((u8 *)self + 4); }

static inline bool &held(Repeat *self, s32 dir)
{
    return *(bool *)((u32)dir + (u32)self + 0x17D);
}

extern "C" s32 func_00152250(Repeat *self, s32 dir)
{
    Pad *pad = &D_006496F8;
    bool down = false;
    switch (dir) {
    case 0: {
        u32 mask = pad->buttons & 4;
        down = mask != 0;
        if (pad->y < -0.3f)
            down = true;
        break;
    }
    case 1: {
        u32 mask = pad->buttons & 8;
        down = mask != 0;
        if (pad->y > 0.3f)
            down = true;
        break;
    }
    case 2: {
        u32 mask = pad->buttons & 16;
        down = mask != 0;
        if (pad->x < -0.3f)
            down = true;
        break;
    }
    case 3: {
        u32 mask = pad->buttons & 32;
        down = mask != 0;
        if (pad->x > 0.3f)
            down = true;
        break;
    }
    }
    if (down) {
        if (held(self, dir)) {
            if (part(self)->ticks[dir]++ >= part(self)->delay[dir]) {
                part(self)->ticks[dir] = 0;
                part(self)->delay[dir] = 5;
                return true;
            }
        } else {
            held(self, dir) = true;
            part(self)->delay[dir] = 30;
            return true;
        }
        held(self, dir) = true;
    } else {
        part(self)->ticks[dir] = 0;
        held(self, dir) = false;
        part(self)->delay[dir] = 30;
    }
    return false;
}
