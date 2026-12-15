#include "common.h"

struct ClutBlender { void initialize(const char *, bool); };
struct S { s32 h0; ClutBlender cb; u8 pad[0x23]; f32 f28; u8 pad2[4]; s32 h30; s32 h34; u8 b38; u8 pad3[3]; s32 h3C; };

extern "C" void func_0010A7FC(S *p, s32 a, const char *b, s32 c, s32 d)
{
    p->h0 = a;
    p->cb.initialize(b, false);
    p->h30 = c;
    p->h34 = d;
    p->f28 = 2.0f;
    p->h3C = 1;
    p->b38 = 1;
}
