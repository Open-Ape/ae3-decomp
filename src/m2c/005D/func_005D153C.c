#include "common.h"
#include "m2c_macros.h"

void func_0023C3D8(s32, s32);
void func_0023C898(void *, f32);
f32 func_0023CAE8(s32, s32);
s32 func_00268B04(void *, f32);
extern f32 D_00635488;

void func_005D153C(void *self, void *source)
{
    void *owner = M2C_FIELD(source, void **, 0x20);
    void *target;
    s32 count;
    s32 ch;
    u8 *p;
    f32 limit;

    M2C_FIELD(self, f32 *, 0x9C) = -1.0f;
    target = M2C_FIELD(owner, void **, 0xFC);
    func_0023C3D8((s32)target, (s32)(self + 0x50));
    func_0023C898(target, 0.0f);
    func_00268B04(owner, 0.0f);

    ch = M2C_FIELD(self, s8 *, 0x70);
    count = 0;
    p = self + 0x71;
    while (ch) {
        ch = *p++;
        count++;
    }
    if (count == 0) {
        f32 position = func_0023CAE8((s32)target, 0);
        limit = M2C_FIELD(self, f32 *, 0xA0);
        if (position < limit || limit < 0.0f)
            M2C_FIELD(self, f32 *, 0x9C) = func_0023CAE8((s32)target, 0) - D_00635488;
    }
}
