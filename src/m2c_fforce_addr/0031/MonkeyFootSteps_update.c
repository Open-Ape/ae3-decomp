/* matching device: force address registers for the indexed time and name loads. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

/* The update at 00314B50 fills at most two times from the current animation. */
typedef struct {
    u8 *owner;
    s32 index;
    f32 rate;
    f32 times[2];
    s32 count;
} KeyTimes;

typedef struct { s128 lo, hi; } Name;
typedef struct { u8 handle[16]; Name name; } Work;

extern u8 D_007078D8[], D_007078E0[];
void MonkeyFootSteps_readMotion(KeyTimes *);
void surface_playSound(s128, void *, void *, void *);
void effects_playAt(void *, const Name *, s128);

/* While a monkey walks or runs, plays the footstep sound of the ground when a foot comes down and, if wanted, starts
 * the effect of that ground. */
void MonkeyFootSteps_update(KeyTimes *self, void *effect, s32 enabled)
{
    Work w;
    u8 *owner = self->owner;
    enabled = (u8)enabled;
    if (self->index != M2C_FIELD(owner, s32 *, 0xFC)) {
        MonkeyFootSteps_readMotion(self);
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

        surface_playSound(M2C_FIELD(owner, s128 *, 0x40), effect, D_007078D8, D_007078E0);
        if (!enabled || !effect)
            break;

        s128 lo = M2C_FIELD(effect, s128 *, 0xC0);
        s32 empty = 0;
        if (emptyName(lo))
            empty = emptyName(M2C_FIELD(effect, s128 *, 0xD0)) != 0;
        if ((u8)empty)
            break;

        u8 *obj = self->owner;
        s128 hi = M2C_FIELD(effect, s128 *, 0xD0);
        /* matching device: fetch the high name half before storing the low half. */
        asm("" : "+r"(lo) : "r"(hi));
        w.name.lo = lo;
        s128 pos = M2C_FIELD(obj, s128 *, 0x40);
        w.name.hi = hi;
        effects_playAt(&w.handle, &w.name, pos);
        break;
    }
    self->rate = rate;
}
