#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x6D4];
    f32 speed;
    u8 pad6D8[0x1C];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
    u8 pad730[16];
    void (*next)(Self *);
    u8 pad744[12];
#ifndef VERSION_SCPS_15096
    f32 scale;   /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    u8 pad754[4];
#ifndef VERSION_SCPS_15096
    bool active; /* not in the Japanese version */
#endif
    s32 pad75C[7];
    s32 state;
};

extern "C" {
extern f32 game_pictureTime;
s32 MGSPlayerBody_chooseAction(Self *);
void MGSPlayerBody_stateStandOrRun(Self *);
extern Name D_007416C0[];
struct MTState;
extern MTState gameRandom;
u32 Random_next(MTState *);
f32 MGSPlayerBody_playMotion(Self *, const Name &, f32, f32);
s32 mgsStage_getAlertState();
void MGSPlayerBody_stateShowExclamation(Self *);
}

/* State of the player after standing still for 60 seconds: sneezes, yawns, shivers or does something else, chosen by
 * chance; any input ends it. */
extern "C" void MGSPlayerBody_statePlayIdleMotion(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_007416C0[(Random_next(&gameRandom) >> 7) & 3], 1.0f, 0);
        self->duration -= game_pictureTime;
    }
    if (!MGSPlayerBody_chooseAction(self)) {
        self->flags |= 0x20;
        self->timer += game_pictureTime;
        if (self->state != mgsStage_getAlertState() && mgsStage_getAlertState() == 1) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = MGSPlayerBody_stateShowExclamation;
        } else if (self->timer >= self->duration || self->speed > 0 || (self->flags & 0x800000)) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = MGSPlayerBody_stateStandOrRun;
        }
    }
}
