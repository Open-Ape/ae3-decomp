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
void stageCommand_killPlayer(int);
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
}

/* Player state: dies while crawling under a low ceiling; he cries out but keeps his motion, and nothing leads out of
 * this state. */
extern "C" void MGSPlayerBody_stateDieInTunnel(Actor *self)
{
    if (self->timer == 0) {
        sound_playAt(Name(D_006FF700), self->pos, 64, 64, 0, 0, 0, 1.0f);
    }
    stageCommand_killPlayer(0);
    self->flags |= 0x320;
    self->timer += game_pictureTime;
    self->mode = 15;
}
