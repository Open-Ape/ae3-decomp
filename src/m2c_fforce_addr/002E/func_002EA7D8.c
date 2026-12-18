/* matching device: force address registers for the indexed time and name loads. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

/* The update at 002EA6EC fills at most two times from the current animation. */
typedef struct {
    u8 *owner;
    s32 index;
    f32 rate;
    f32 times[2];
    s32 count;
} KeyTimes;

typedef struct { s128 lo, hi; } Name;
typedef struct { u8 handle[16]; Name name; } Work;

extern u8 D_007001A0[], D_007001A8[];
void func_002EA6EC(KeyTimes *);
void func_00237E84(s128, void *, void *, void *);
void func_00165578(void *, const Name *, s128);

void func_002EA7D8(KeyTimes *self, void *effect, s32 enabled)
{
    Work w;
    u8 *owner = self->owner;
    enabled = (u8)enabled;
    if (self->index != M2C_FIELD(owner, s32 *, 0xFC)) {
        func_002EA6EC(self);
        return;
    }

    s32 count = self->count;
    if (!count)
        return;
    f32 rate = M2C_FIELD(owner, f32 *, 0x100);
    f32 old = self->rate;
    if (rate == old)
        return;

    s32 i;
    for (i = 0; i < count; ++i) {
        f32 time = self->times[i];
        if (!(time <= rate && old < time))
            continue;

        func_00237E84(M2C_FIELD(owner, s128 *, 0x40), effect, D_007001A0, D_007001A8);
        if (!enabled || !effect)
            break;

        s128 lo = M2C_FIELD(effect, s128 *, 0xC0);
        s32 empty = 0;
        if (EQ128_ZERO(lo))
            empty = EQ128_ZERO(M2C_FIELD(effect, s128 *, 0xD0)) != 0;
        if ((u8)empty)
            break;

        u8 *obj = self->owner;
        s128 hi = M2C_FIELD(effect, s128 *, 0xD0);
        /* matching device: fetch the high name half before storing the low half. */
        asm("" : "+r"(lo) : "r"(hi));
        w.name.lo = lo;
        s128 pos = M2C_FIELD(obj, s128 *, 0x40);
        w.name.hi = hi;
        func_00165578(&w.handle, &w.name, pos);
        break;
    }
    self->rate = rate;
}
