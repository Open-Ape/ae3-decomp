#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Actor {
    u8 pad[0x210];
    s128 pos;
    u8 pad220[0x4D4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x18];
    f32 timer, velocity;
    u8 pad724[8];
    f32 duration, speed;
    u8 pad734[12];
    void (*next)(Actor *);
    f32 height;
};

extern "C" {
extern f32 game_pictureTime;
extern char D_006FF700[];
extern Name D_006FF820;
void stageCommand_killPlayer(int);
char *mgsGameoverScreen_pickStream();
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
}

/* Player state: has fallen out of the level or into a deadly area; the figure keeps falling faster while the stage ends. */
extern "C" void MGSPlayerBody_stateFallToDeath(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF820, 1.0f, 0);
        self->duration -= game_pictureTime;
        mgsGameoverScreen_pickStream();
        self->height = 0;
        self->velocity = self->speed;
        sound_playAt(Name(D_006FF700), self->pos, 64, 64, 0, 0, 0, 1.0f);
    }
    stageCommand_killPlayer(0);
    self->flags |= 0x320;
    self->timer += game_pictureTime;
    self->mode = 15;
    self->height += self->velocity;
    self->velocity -= 0.2f;
}
