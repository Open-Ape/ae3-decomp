#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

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
};

extern "C" {
extern f32 game_pictureTime;
s32 MGSPlayerBody_chooseAction(Self *);
void MGSPlayerBody_stateStandOrRun(Self *);
extern const char D_006FE540[], D_006FE550[];
extern Name D_006FE520;
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void attentionMark_showExclamation(s32, s32);
}

/* State of the player: starts with a mark above his head when somebody has become suspicious and he has been standing
 * still for 5 seconds. */
extern "C" void MGSPlayerBody_stateShowExclamation(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, Name(D_006FE540), 1.0f, 0);
        self->duration -= game_pictureTime;
        Matrix_00277E6C m = Puppet_markMatrixByName(self, Name(D_006FE520));
        Name name(D_006FE550);
        attentionMark_showExclamation((s32)m.r, (s32)&name);
    }
    if (!MGSPlayerBody_chooseAction(self)) {
        self->flags |= 0x20;
        self->timer += game_pictureTime;
        if (self->timer >= self->duration || self->speed > 0 || (self->flags & 0x800000)) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = MGSPlayerBody_stateStandOrRun;
        }
    }
}
