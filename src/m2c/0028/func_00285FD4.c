/* Adds a type-4 entry (two vectors, three floats, an id) through func_00285D80; the second radius is the
   first one when the flag is set, else zero. */
#include "common.h"

typedef struct Entry {
    s32 type;
    f32 f4;
    f32 f8;
    s32 id;
    f32 f10;
    f32 f14;
    u8 pad18[8];
    u128 a;
    u128 b;
    u8 pad40[0x40];
    s32 frame;
} Entry;

Entry *func_00285D80(void);
extern s32 D_0064AE10;

void func_00285FD4(u128 a, u128 b, s32 id, u8 flag, f32 f8, f32 f4, f32 r)
{
    Entry *e = func_00285D80();
    e->type = 4;
    e->a = a;
    e->b = b;
    e->f8 = f8;
    e->f4 = f4;
    e->f10 = r;
    if (flag)
        e->f14 = r;
    else
        e->f14 = 0.0f;
    e->id = id;
    e->frame = D_0064AE10;
}
