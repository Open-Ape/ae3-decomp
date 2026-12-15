#include "common.h"

typedef struct { u8 pad[0x28]; s32 i28; s32 i2C; s32 i30; s32 i34; s32 i38; u8 pad2[0x28]; u8 b64; } S;

void func_002B1938(S *p, f32 t) {
    s32 n = (s32)t;
    p->i34 = 0;
    p->b64 = 1;
    p->i28 = (s32)(t * 0.0001f);
    p->i2C = (n % 10000) / 1000;
    p->i30 = (n % 1000) / 100;
    p->i38 = (n % 100) / 10;
}
