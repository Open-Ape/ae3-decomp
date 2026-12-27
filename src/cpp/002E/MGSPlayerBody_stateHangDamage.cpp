#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Actor {
    u8 pad[0x6D0];
    f32 delay;
    u8 extra[0x20];
    s32 flags;
    u8 gap[0x24];
    f32 timer;
    u8 data[0xC];
    f32 duration;
    u8 tail[0x10];
    void (*next)(Actor *);
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FF6A0;
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
void MGSPlayerBody_stateHang(Actor *);

/* Player state: flinches while hanging from a ledge without letting go; cannot be hit for 64 frames afterwards. */
void MGSPlayerBody_stateHangDamage(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF6A0, 1.0f, 0);
        self->duration -= game_pictureTime;
    }
    self->flags |= 0x4321;
    self->timer += game_pictureTime;
    if (self->timer >= self->duration) {
        self->next = MGSPlayerBody_stateHang;
        self->timer = 0;
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->delay = game_pictureTime * 64.0f;
    }
}
}
