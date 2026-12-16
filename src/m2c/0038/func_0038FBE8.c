#include "common.h"
#include "m2c_macros.h"
void func_002889A8(void *, f32, f32, f32, f32);
f32 func_0036DA14(f32);
s32 func_0038E4E0(void **, s32);

void func_0038FBE8(void *self, s32 index, f32 progress, f32 scale) {
    f32 dy;
    f32 dx;
    f32 expand;
    f32 y1;
    f32 x2;
    f32 x1;
    f32 y2;
    void *rect;

    rect = (void *)func_0038E4E0(self, index);
    dx = M2C_FIELD(rect, f32 *, 0x70);
    dy = M2C_FIELD(rect, f32 *, 0x74);
    x1 = M2C_FIELD(rect, f32 *, 0x60) + dx;
    y1 = M2C_FIELD(rect, f32 *, 0x64) + dy;
    x2 = M2C_FIELD(rect, f32 *, 0x68) + dx;
    y2 = M2C_FIELD(rect, f32 *, 0x6C) + dy;
    expand = (y2 - y1) * (scale * func_0036DA14(1.0f - progress));
    func_002889A8(*(void **)((index * 0x18) + M2C_FIELD(self, u8 **, 8)), x1, y1 - expand, x2, y2 + expand);
}
