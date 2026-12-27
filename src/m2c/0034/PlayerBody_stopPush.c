#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct {
    u8 pad0[0x200];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    v4si f210;
    v4si f220;
    v4si f230;
    u8 pad240[0x5AC];
    f32 f7EC;
    f32 f7F0;
    u8 pad7F4[4];
    f32 f7F8;
    f32 f7FC;
    f32 f800;
} Obj;

void PlayerBody_stopPush(Obj *o)
{
    v4si z = SetY((v4si)(__int128_t)0, 0.0f);
    o->f7F8 = 0.0f;
    o->f800 = 0.0f;
    o->f7FC = 0.0f;
    o->f7F0 = 0.0f;
    o->f7EC = 0.0f;
    o->f210 = z;
    o->f230 = z;
    o->f204 = 0.0f;
    o->f220 = z;
    o->f200 = 0.0f;
}
