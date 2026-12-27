#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/BreathEntity.h"

/* Layouts inferred from the spawn timer, the mode switch and the name copies. */
struct Quads { s128 lo, hi; };
struct Name {
    /* matching device: written through a union member so the copy keeps the retail order. */
    union { s128 word[2]; char text[32]; };
    void set(const Quads &q) { word[0] = q.lo; word[1] = q.hi; }
};
struct Timer;
/* matching device: the matched definition takes a plain f32 pointer. */
extern "C" void Timer_set(Timer *, f32);
struct Timer {
    f32 time;
    Timer() {}
    Timer(f32 start) { Timer_set(this, start); }
};

extern "C" {
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void EntityOwnedEffectList_add(void *, void *);
f32 Timer_get(Timer *);
void Timer_advance(Timer *, f32);
s128 *PathMotion_getPosition(void *);
void playSoundWithVolumeAt(const Name &, s128, f32);
/* matching device: the matched definition declares the second argument as s32. */
void BreathPuff_construct(void *, BreathEntity *, void *);
extern Quads D_00716860, D_00716880, D_007168A0;

/* Lets the object blow and pause in turn, 3 seconds and 0.1 seconds or as its movement along the path says, with a new
 * puff every eighth frame. */
void BreathEntity_updateBlowing(BreathEntity *self)
{
    Name name;
    Timer_advance((Timer *)&self->f464, 1.0f);
    switch (self->f460) {
    case 0: {
        if (!(self->frames & 7)) {
            self->f44C = 1;
            void *child = ::operator new(0x310);
            BreathPuff_construct(child, self, (u8 *)&self->settings.f000);
            EntityOwnedEffectList_add(self->states, child);
        }
        s32 start = !(s32)self->callback ? Timer_get((Timer *)&self->f464) > 3.0f : !(u8)self->moves;
        /* matching device: test the flag as a byte, which keeps the retail mask. */
        if ((u8)start) {
            *(Timer *)&self->f464 = Timer(0.0f);
            name.set(D_00716860);
            playSoundWithVolumeAt(name, *PathMotion_getPosition((u8 *)self->motion), 3.0f);
            self->f460 = 1;
        }
        break;
    }
    case 1: {
        u8 stop;
        if (!(s32)self->callback)
            stop = Timer_get((Timer *)&self->f464) > 0.1f;
        else
            stop = (u8)self->moves;
        if (stop) {
            *(Timer *)&self->f464 = Timer(0.0f);
            name.set(D_00716880);
            playSoundWithVolumeAt(name, *PathMotion_getPosition((u8 *)self->motion), 3.0f);
            name.set(D_007168A0);
            playSoundWithVolumeAt(name, m2c_ee_vec4_bits(3.0f, -48.0f, -106.0f, 0.0f), 3.0f);
            self->f460 = 0;
        }
        break;
    }
    }
}
}
