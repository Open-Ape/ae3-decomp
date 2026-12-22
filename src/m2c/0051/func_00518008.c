#include "common.h"

typedef struct { u8 pad[0x10]; s32 a[8]; u8 pad2[0x60 - 0x30]; s32 b[4]; } Sub;
typedef struct { u8 pad[0xC]; Sub sub; u8 pad3[0x7C - 0xC - 0x70]; s32 c; } Src;
typedef struct { u8 pad[0x20]; s32 a[8]; s32 b[4]; s32 c; } Dst;
void func_00518008(Dst *arg0, Src *arg1) {
    s32 i;
    s32 j;
    Sub *s;
    for (i = 0; i < 8; i++) {
        s = &arg1->sub;
        arg0->a[i] = s->a[i];
    }
    for (j = 0; j < 4; j++) {
        arg0->b[j] = s->b[j];
    }
    arg0->c = arg1->c;
}
