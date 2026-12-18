#include "common.h"
#include "m2c_macros.h"

/* matching device: -fno-expensive-optimizations keeps the list and vector setup in order. */
void *_Znwj(u32);
int func_00221644(void);
void func_0034C9A8(void *, void *);
int func_00352AF8(void *, void *);
void func_00352CA4(void *);
u128 func_0047DACC(u128, f32);
void func_005B0878(void *, s32, s128, s128, f32, f32, f32);
void func_005B090C(s32 **, s32, s32, s32, s32, f32);
extern s32 D_006B39C8;
extern s32 D_006B3B00;

s32 **func_0034C4F4(void *arg)
{
    s128 params[3];
    s32 **item;
    s32 **state;
    u8 *list;

    u8 *owner = arg;
    state = _Znwj(0x1A0);
    func_0034C9A8(state, owner);
    list = M2C_FIELD(owner, void **, 0x40C);
    *state = &D_006B39C8;
    func_00352CA4(list);
    f32 height = M2C_FIELD(owner, f32 *, 0x5C);
    M2C_FIELD(list, s32 *, 0x18) = 0x14;
    s128 vector = M2C_FIELD(owner, s128 *, 0x20);
    M2C_FIELD(list, s32 *, 0x1C) = 0;
    u128 pos = func_0047DACC(vector, height);

    f32 distance = 10.0f;
    /* matching device: pin the angle to the middle argument register. */
    register f32 angle asm("$f13") = 3.1415923f;
    f32 radius = 20.0f;
    func_005B0878(params, 8, (s128)pos, (s128)0, distance, angle, radius);

    item = _Znwj(0x80);
    func_005B090C(item, func_00221644(), (s32)params, (s32)owner, 18, 1.0f);
    *item = &D_006B3B00;
    func_00352AF8(list, item);
    return state;
}
