#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Obj2C7 {
    s128 pos;
    u8 pad10[0x200];
    f32 f210;
    f32 f214;
    u8 pad218[0x24];
    s32 f23C;
    u8 pad240[0x48];
    s32 f288;
    u8 pad28C[0x10];
    s32 f29C;
};

extern "C" {
extern char D_006FAE90[];
Name Octaword_fromText(const char *) throw();
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);
}

/* Begins the defeat of the robot: the drills run down, and the explosions follow in the next frame. */
extern "C" void MGSMetalBody_stateBeaten(Obj2C7 *self)
{
    /* matching device: reserve the slot before the Name temporary. */
    u8 reserved[32];
    self->f23C = 0;
    self->f288 = 0x24;
    self->f210 = *(f32 *)&self->f23C;
    self->f214 = 0.001f;
    self->f29C = sound_playAt(Octaword_fromText(D_006FAE90), self->pos, 64, 64, 0, 0, 0, 1.0f);
}
