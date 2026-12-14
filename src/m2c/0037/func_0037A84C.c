#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0036252C(Name *, s32, s32, s32, s32, s32, s32);

void func_0037A84C(Name *name, s32 a)
{
    Name copy = *name;
    func_0036252C(&copy, a, 0x40, 0x40, 0, 0, 0);
}
