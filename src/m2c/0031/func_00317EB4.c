#include "common.h"

typedef struct { s128 lo, hi; } Name;

extern const Name D_00708B40;
extern const Name D_00708B60;
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

static inline void spawn(const Name *n, s128 position)
{
    Name name = *n;
    func_0036252C(&name, position, 64, 64, 0, 0, 0, 1.0f);
}
void func_00317EB4(s128 position)
{
    spawn(&D_00708B40, position);
    spawn(&D_00708B60, position);
}
