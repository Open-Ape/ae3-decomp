#include "common.h"

struct Name { s128 a, b; };

/* Field types inferred from the state switch, timer updates and virtual call. */
struct Target {
    u8 pad[0xFC];
    s32 handle;
};

struct Listener {
    void (**vt)(Listener *, s32);
};

struct Self {
    u8 pad[0x120];
    u8 flag120;
    u8 pad121[0x250 - 0x121];
    Listener listener;
    u8 pad254[0x26C - 0x254];
    Target *target;
    u8 pad270[0x2B4 - 0x270];
    f32 time;
    u8 pad2B8;
    u8 flag2B9;
    u8 pad2BA[0x484 - 0x2BA];
    s32 state;
    f32 elapsed;
};

extern "C" {
void screenGhost_start(f32, f32);
f32 Animator_getLength(s32, s32);
void vibration_play(s32, Name *, f32, f32);
s32 isInsideSpan(f32, f32, f32);
void ButtonEntity_changeState(Self *);
extern f32 game_pictureTime;
extern const Name D_00716D30;
}

/* One step of a button for the kung-fu costume: after a hit, or at once if it starts switched on, it changes, plays
 * its animation once and stays on. */
extern "C" void ButtonEntity_updateKungfu(Self *self)
{
    Name key;
    f32 elapsed, frame;
    s32 handle;

    switch (self->state) {
    case 0x64:
        if ((self->flag2B9 != 0) || (self->flag120 != 0)) {
            if (self->flag120 == 0) {
                key = D_00716D30;
                vibration_play(0, &key, 1.0f, 0.5f);
                screenGhost_start(0.7f, 0.6f);
            }
            self->state = 0x65;
            ButtonEntity_changeState(self);
        }
        break;
    case 0x67:
advance:
        frame = game_pictureTime;
        elapsed = self->elapsed + frame;
        self->elapsed = elapsed;
        if (isInsideSpan(elapsed, 0.2f, frame) != 0) {
            self->listener.vt[0](&self->listener, 1);
        }
        break;
    case 0x66:
        self->time = Animator_getLength(self->target->handle, 0);
        self->state = 0x67;
        self->elapsed = 0.0f;
        goto advance;
    case 0x65:
        handle = self->target->handle;
        self->time += game_pictureTime;
        if (Animator_getLength(handle, 0) < self->time) {
            self->time = Animator_getLength(handle, 0);
            self->state = 0x66;
        }
        break;
    }
}
