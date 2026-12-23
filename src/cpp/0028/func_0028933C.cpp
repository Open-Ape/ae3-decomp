#include "common.h"

/* Partial layout shared with the caller that populates the two vectors. */
struct Item_00289244;
struct State_00289244 {
    s32 field0;
    Item_00289244 *item;
    s32 handle;
    f32 fieldC;
    s32 field10, field14, field18;
    u128 first, second;
    u8 enabled;
};

extern "C" {
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001E4BC4(void *, f32, f32, f32, f32, f32, u32);
void func_001E4A64(void *, f32, f32, f32, f32, f32, u32);
}

extern "C" void func_0028933C(State_00289244 *obj, u8 enabled)
{
    /* matching device: keep the scale in f20 and reload zero into the final argument register. */
    register f32 scale asm("$f20");
    register f32 zero asm("$f16");
    s32 handle;
    obj->enabled = enabled;
    /* matching device: preserve the additional floating-point save slot. */
    asm("" ::: "$f21");
    if (enabled) {
        if (!(u8)func_0037052C(obj->handle))
            return;
        handle = obj->handle;
        scale = 1.0f;
    } else {
        if (!(u8)func_0037052C(obj->handle))
            return;
        handle = obj->handle;
        scale = 0.0f;
    }

    void *target = func_003704E8(handle);
    zero = 0.0f;
    func_001E4BC4(target, scale, scale, scale, scale, zero, 2);
    zero = 0.0f;
    func_001E4A64(target, scale, scale, scale, scale, zero, 2);
}
