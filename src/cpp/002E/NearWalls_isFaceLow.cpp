#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline f32 GetX(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    union {
        s32 i;
        f32 f;
    } u;
    u.i = i;
    return u.f;
}

static inline f32 GetY(v4si v)
{
    return GetX(__builtin_mips5900_prot3w(v));
}

struct Obj {
    v4si *rows;
};

extern "C" const f32 D_006FFD54;

/* Tells whether a wall triangle rises at most 4 units above a height, so that it does not block the player. */
extern "C" bool NearWalls_isFaceLow(Obj *o, s32 row, f32 x)
{
    f32 m = D_006FFD54;
    s32 i;

    for (i = 0; i < 3; i++)
    {
        s32 idx = row * 5 + i;
        m = m >? GetY(o->rows[idx]);
    }
    if (m - x > 4.0f)
        return false;
    return true;
}
