#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct State {
    u8 pad[0x6D4];
    float speed;
    int pad6D8, pressedButtons;
    u8 pad6E0[0x14];
    s32 flags;
    u8 pad6F8[8];
    s32 action;
    int current;
    u8 pad708[0x10];
    u8 active;
    f32 timer;
    u8 pad720[12];
    f32 duration;
    int pad730;
    f32 ratio;
    u8 pad738[8];
    void (*next)(State *);
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FF490;
f32 MGSPlayerBody_playMotion(State *, Name, f32, f32) throw();
int MGSPlayerBody_reactToHit(State *);
void MGSPlayerBody_stateBoxStandUp(State *);
void MGSPlayerBody_stateBoxTakeOff(State *);
}

/* Player state: sits still under the box until he takes it off or the stick has been pushed for 12 frames. */
extern "C" void MGSPlayerBody_stateBoxSit(State *self)
{
    if (self->timer == 0.0f) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF490, 1.0f, 0.0f);
        self->duration -= game_pictureTime;
        self->timer = game_pictureTime;
    }
    self->action = self->current;
    self->flags |= 0x2040;
    if (MGSPlayerBody_reactToHit(self))
        return;
    if (self->flags & 0x800000)
        self->flags |= 0x20;
    if (self->pressedButtons & 0x1000) {
        self->flags |= 0x10;
        self->timer = 0.0f;
        self->next = MGSPlayerBody_stateBoxTakeOff;
    } else if (self->speed > 0.0f && !(self->flags & 0x800000)) {
        self->timer += game_pictureTime;
        if (self->timer > game_pictureTime * 12.0f) {
            self->flags |= 0x10;
            self->timer = 0.0f;
            self->next = MGSPlayerBody_stateBoxStandUp;
        }
    } else {
        self->timer = game_pictureTime;
    }
}
