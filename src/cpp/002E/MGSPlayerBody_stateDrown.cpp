#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Matrix {
    s128 row[4];
};

struct Effect {
    s128 q;
    Effect(const Effect &);
};

struct Actor {
    u8 pad[0x210];
    s128 pos;
    u8 pad220[0x4D4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x18];
    f32 timer, countdown;
    u8 pad724[8];
    f32 duration;
};

extern "C" {
extern f32 game_pictureTime;
extern char D_006FF700[];
extern Name D_006FF780;
extern Name D_006FF7A0;
extern Name D_006FF7C0;
extern char D_006FF7E0[];
extern char D_006FF7F0[];
extern char D_006FF7F8[];
void stageCommand_killPlayer(int);
char *mgsGameoverScreen_pickStream();
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
void Matrix_construct(Matrix *);
s32 Puppet_getMarkMatrixByName(Actor *, const Name &, Matrix *);
Effect effects_playAt(Name, s128);
s32 vibration_play(s32, const Name &, f32, f32) throw();
}

/* Player state: has got too deep into water and dies, with a splash every 0.3 seconds. */
extern "C" void MGSPlayerBody_stateDrown(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF780, 1.0f, 0);
        self->duration -= game_pictureTime;
        mgsGameoverScreen_pickStream();
        sound_playAt(Name(D_006FF700), self->pos, 64, 64, 0, 0, 0, 1.0f);
        self->countdown = 0;
        Matrix m;
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(self, Name(D_006FF7A0), &m);
        effects_playAt(Name(D_006FF7E0), m.row[3]);
        vibration_play(0, Name(D_006FF7F0), 1.0f, 1.0f);
    }
    self->countdown -= game_pictureTime;
    stageCommand_killPlayer(0);
    if (self->countdown < 0) {
        Matrix m;
        Matrix_construct(&m);
        Puppet_getMarkMatrixByName(self, Name(D_006FF7C0), &m);
        self->countdown = 0.3f;
        effects_playAt(Name(D_006FF7F8), m.row[3]);
    }
    self->timer += game_pictureTime;
    self->mode = 15;
    self->flags |= 0x320;
}
