#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0048C3A4(void *, u128, u128, u128, f32, s64);
extern s64 D_006A2F28;
extern u8 D_006B13A0[];

void *func_003152C4(void *owner, u8 flag)
{
    void *obj = _Znwj(0x70);
    M2C_FIELD(obj, void **, 4) = owner;
    M2C_FIELD(obj, void **, 0) = D_006B13A0;
    func_0048C3A4(obj + 0x10, 0, 0, 0, 0.0f, D_006A2F28++);
    M2C_FIELD(obj, u8 *, 0x68) = flag & 255;
    M2C_FIELD(obj, f32 *, 0x60) = -1.0f;
    return obj;
}
