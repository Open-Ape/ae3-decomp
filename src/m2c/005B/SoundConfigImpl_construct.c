/* Initialiser of a 0x64-byte record: flag bytes at 0x00/0x60, ints 0x04-0x0C and 0x20, a (0,0,0,1) vector stored
   as floats at 0x10-0x1C, a (0,0,0,1) quaternion at 0x30 taken from vf0, and two zero quadwords at 0x40/0x50.
   The 48-byte frame is three dead 16-byte locals; the statement order below is what reproduces retail's schedule. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

typedef struct {
    u8 b0;
    s32 i4;
    s32 i8;
    s32 iC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 i20;
    u8 pad24[0xC];
    v4sf v30;
    u128 q40;
    u128 q50;
    u8 b60;
} Obj;

void SoundConfigImpl_construct(Obj *p) {
    u128 t[3];

    p->i4 = 0;
    p->f1C = 1.0f;
    p->i8 = 0;
    p->iC = 0;
    p->b60 = 0;
    p->f18 = 0;
    p->q50 = 0;
    p->f14 = 0;
    p->q40 = 0;
    p->f10 = 0;
    p->i20 = 0;
    p->v30 = vz;
    p->b0 = 0;
}
