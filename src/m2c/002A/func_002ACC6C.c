#include "common.h"

typedef struct { u8 pad[6]; s16 h6; } R;
typedef struct { u8 pad[4]; u8 b4; u8 pad2[0x33]; f32 f38; u8 pad3[8]; s32 f44; } S;
R *func_0029157C(S *, s32);

static inline u128 MaxW(s32 a, s32 b) { u128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline u128 MinW(s32 a, s32 b) { u128 r; __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 LowW(u128 v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

void func_002ACC6C(S *p, s32 n) {
    R *r = func_0029157C(p, n);
    s32 v;
    p->b4 = 0;
    p->f38 = 240.0f;
    v = LowW(MinW(LowW(MaxW(n, 0)), 9999));
    p->f44 = v;
    r->h6 = v;
}
