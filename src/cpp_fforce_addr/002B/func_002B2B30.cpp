/* matching device: -fforce-addr separates the three indexed timer addresses. */
#include "common.h"

/* Three parallel arrays of five timers start at 0x14, 0x28 and 0x3C. */
struct Row { f32 timer[5]; };
struct Timers {
    u8 pad[0x14];
    Row limit;
    f32 elapsed[5];
    f32 remaining[5];
};

extern "C" {
extern s32 D_00692658[];
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
}

extern "C" void func_002B2B30(Timers *self)
{
    for (s32 i = 0; i < 5; ++i) {
        if ((u8)func_0037052C(D_00692658[i])) {
            if (self->remaining[i]-- <= 0.0f)
                func_001F0268(func_003704E8(D_00692658[i]));
            if (self->elapsed[i] >= self->limit.timer[i])
                self->elapsed[i] = 0.0f;
            else
                self->elapsed[i] += 1.0f;
        }
    }
}
