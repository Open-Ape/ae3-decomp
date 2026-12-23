#include "common.h"

typedef struct { s128 a, b; } Name;

extern const Name D_0071FA40, D_0071FA60;
s32 func_003A5C60(u8 *, s32, s32, u8 *);
s32 func_00362178(const Name *);
f32 func_003A5D04(void *);
void func_003A61BC(void *, s32, f32, f32);
void func_0028FA34(s32, s32, f32, f32);

s32 VehicleEntity_tank_onHit(u8 *self, s32 a, s32 b, u8 *info)
{
    Name key;
    s32 result = func_003A5C60(self, a, b, info);
    if (result) {
        key = D_0071FA40;
        func_00362178(&key);
        if (!self[0xA34])
            return 2;
        f32 delta = -*(f32 *)(info + 32);
        delta *= func_003A5D04(self);
        f32 *value = (f32 *)(self + 0x60);
        *value += delta;
        if (value[1] < *value)
            *value = value[1];
        f32 scale = 1.0f;
        func_003A61BC(self + 0x754, 2, 0.4f, scale);
        key = D_0071FA60;
        func_0028FA34(0, (s32)&key, scale, scale);
    }
    return result != 0;
}
