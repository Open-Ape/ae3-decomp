#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0035B258(s32, Name *, u128, s32, s32, s32);

extern s32 D_00697D4C;

void func_0036484C(Name *name, u128 a, s32 b)
{
    Name copy = *name;
    func_0035B258(D_00697D4C, &copy, a, b, 0, 0);
}
