#include "common.h"

typedef struct { u8 pad[0xC]; u8 bC; u8 pad2[3]; } E;
typedef struct { u8 pad[0xF0]; u8 bF0; u8 pad2[0xD7]; s32 h1C8; u8 pad3[8]; E *h1D4; u8 pad4[4]; s32 h1DC; } S;
typedef struct { u128 a, b; } Name;
s32 func_0010EFA4(S *, s32);
void Octaword_fromText(Name *, s32);
s32 func_00276B68(S *, Name *, s32, s32, f32);

void func_0010F00C(S *p, s32 i) {
    Name b;
    p->h1DC = i;
    Octaword_fromText(&b, func_0010EFA4(p, i));
    func_00276B68(p, &b, 1, 0, 0.0f);
    E *list = p->h1D4;
    u32 offset = (u32)p->h1DC << 4;
    /* matching device: calculate the byte offset before clearing the field. */
    __asm__ volatile("" : : "r"(offset));
    p->h1C8 = 0;
    p->bF0 = ((E *)(offset + (u32)list))->bC;
}
