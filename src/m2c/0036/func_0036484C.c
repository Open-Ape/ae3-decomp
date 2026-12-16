#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_0035B258(s32, Name *, u128, s32, s32, s32, f32);

extern s32 D_00697D4C;

s32 func_0036484C(const void *name, u128 a, s32 b, f32 t)
{
    Name copy = *(const Name *)name;
    return func_0035B258(D_00697D4C, &copy, a, b, 0, 0, t);
}
