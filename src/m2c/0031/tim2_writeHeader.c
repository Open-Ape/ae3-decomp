#include "common.h"

typedef struct { u8 pad[0x80]; s32 f80; u8 pad2[4]; s32 f88; u8 pad3[8]; s16 h94; s16 h96; } S;
extern u8 D_00696EC0[];
s32 memcpy(void *, void *, s32);

/* Writes the head of an empty TIM2 picture with 32 bits per pixel into new memory. */
void tim2_writeHeader(S *p, s32 w, s32 h) {
    s32 n;
    memcpy(p, D_00696EC0, 0x100);
    p->h96 = h;
    p->h94 = w;
    n = w * h * 4;
    p->f88 = n;
    p->f80 = n + 0x80;
}
