#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0036252C(Name *, u128, s32, s32, s32, s32, s32, f32);

typedef struct {
    u8 pad[0xB40];
    Name on;
    Name off;
} Object;

void func_003921C0(Object *self, u8 on, u128 color)
{
    Name copy = *(on ? &self->on : &self->off);
    func_0036252C(&copy, color, 0x40, 0x40, 0, 0, 0, 1.0f);
}
