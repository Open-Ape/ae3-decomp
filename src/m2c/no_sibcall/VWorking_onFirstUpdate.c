#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (xy pair first, zw kept as u128, as wipe_drawPicture) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

typedef struct {
    u8 pad[0x30];
    u128 q30;
} Source;

Source *getPlayer(void);
void cameras_changeByName(void *, s32, f32);

typedef struct {
    u8 pad[0x14];
    u8 *model;
    u8 pad18[0x28];
    u128 q40;
    u128 q50;
} VWorking;

void VWorking_onFirstUpdate(VWorking *self)
{
    Source *s = getPlayer();
    self->q40 = s->q30;
    self->q50 = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    cameras_changeByName(self->model + 0x60, 0, 0.9f);
}
