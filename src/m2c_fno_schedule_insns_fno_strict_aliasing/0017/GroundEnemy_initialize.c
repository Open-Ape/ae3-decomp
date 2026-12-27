/* matching device: -fno-strict-aliasing and -fno-schedule-insns for scheduling and address calculation. */
#include "common.h"

/* The ninth argument occupies a single word. The remaining field types are inferred. */
typedef struct { s32 v; } Word;
typedef struct { u8 pad[0x24C]; s32 height; } Owner;
typedef struct {
    u8 pad0[4]; s32 h4; s32 h8; s32 hC; Owner *owner; s32 h14; s32 h18; s32 h1C;
    u8 pad20[0x20]; Word h40; s32 h44; s32 h48; s32 h4C;
    u8 pad50[0x10]; u8 h60; u8 pad61[3]; s32 h64;
    u8 pad68[0x2C]; s32 h94;
    u8 pad98[0x10]; f32 height; s32 hAC; s32 hB0; u8 hB4; u8 hB5; u8 padB6[2]; f32 hB8; s32 hBC;
    u8 padC0[0x134]; s32 h1F4;
    u8 pad1F8[0x58]; s32 h250; s32 h254;
} State;

/* Sets up the ground enemy's references, starting health, flags and timers during entity construction. */
void GroundEnemy_initialize(State *p, s32 a, s32 b, s32 c, Owner *owner, s32 e, s32 f,
                   s32 g, Word h, s32 i, s32 j, s32 k)
{
    p->h4 = a;
    p->h8 = b;
    p->h44 = i;
    f32 height = owner->height;
    p->h40 = h;
    p->hC = c;
    p->h14 = e;
    p->h48 = j;
    p->height = height;
    p->h18 = f;
    p->h1C = g;
    p->h4C = k;
    p->h1F4 = 0;
    p->h60 = 1;
    p->owner = owner;
    /* matching device: finish storing the owner before resetting the remaining fields. */
    __asm__ volatile("" : : : "memory");
    p->hAC = 0;
    p->h250 = 0;
    p->h254 = 0;
    p->hB8 = 3.0f;
    p->hB0 = 0;
    p->h94 = 0;
    p->hB4 = 0;
    p->hB5 = 0;
    p->h64 = 0;
    p->hBC = 0;
}
