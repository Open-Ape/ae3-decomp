#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct { u8 pad[0x210]; v4si f210; u8 pad2[0x2C]; f32 f24C; u8 pad3[0x530]; v4sf f780; } T;
typedef struct { u8 pad[0x40]; T *f40; } U;
typedef struct { u8 pad[4]; U *f4; } S;
extern f32 game_pictureTime;

v4sf PlayerCameraTarget_getMovement(S *p) {
    T *t = p->f4->f40;
    v4sf v = (v4sf)SetY(t->f210, t->f24C);
    v4sf r;
    r = __builtin_mips5900_vmulf(15, v, game_pictureTime, r);
    return __builtin_mips5900_vadd(15, r, t->f780, r);
}
