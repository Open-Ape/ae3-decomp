// When the mode at 0x58 is 1, takes the object matrix from its vtable, sets the copy row 3 to (0, 0, 0, 1) and passes
// it with the matrix position and a (40, 25, 25, 0) size vector to func_0028572C.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Mat {
    v4si r[4];
};
struct boss_Weak;
struct ObjVt {
    u8 pad0[0x2C];
    void (*GetMatrix)(Mat *, boss_Weak *);
};
struct boss_Weak {
    ObjVt *vt;
    u8 pad4[0x54];
    s32 f58;
};

extern "C" void func_0028572C(s32, v4si, Mat *, v4si, boss_Weak *, s32);

extern "C" void boss_Weak_doPreDraw(boss_Weak *p)
{
    if (p->f58 == 1) {
        Mat m;
        p->vt->GetMatrix(&m, p);
        Mat copy;
        copy.r[0] = m.r[0];
        copy.r[1] = m.r[1];
        copy.r[2] = m.r[2];
        copy.r[3] = m.r[3];
        copy.r[3] = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
        func_0028572C(4, m.r[3], &copy, MakeVec4(40.0f, 25.0f, 25.0f, 0.0f), p, 0);
    }
}
