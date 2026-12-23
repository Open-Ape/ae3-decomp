#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

void func_0037A84C(Name *name, s128 pos, f32 volume)
{
    Name copy = *name;
    func_0036252C(&copy, pos, 0x40, 0x40, 0, 0, 0, volume);
}
