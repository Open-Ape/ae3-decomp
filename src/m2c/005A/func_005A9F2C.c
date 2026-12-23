#include "common.h"

f32 func_003318A0(void *, f32);
f32 func_00331948(f32 *);
void *func_0033E5D8(s32);
f32 func_00345160(void *);
void func_003451C0(void *, f32);
void func_00345570(void *, f32);
void func_003455A4(u8 *, f32, f32);

s32 func_005A9F2C(u8 *self)
{
    u8 *object = *(u8 **)(self + 0x20);
    f32 scale = 0.85f;
    f32 threshold = 0.5f;
    f32 *timer;

    if (!*(s32 *)(object + 0x84C))
        return (s32)func_0033E5D8((s32)object);

    f32 current = func_00345160(object);
    /* matching device: keep the duration in the second float argument register. */
    register f32 duration asm("$f13") = 60.0f;
    if (current < threshold) {
        timer = (f32 *)(self + 0x38);
        func_00345570(object, scale);
    } else {
        func_003455A4(object, 1.8f, duration);
        /* matching device: take the timer address after the scale update. */
        __asm__("" : "+r"(self) : : "memory");
        timer = (f32 *)(self + 0x38);
    }
    func_00331948(timer);
    if (func_003318A0(timer, *(f32 *)(self + 0x38)) < 1.0f) {
        *(s32 *)(object + 0x244) = 0;
        *(s32 *)(object + 0x240) = 0;
        f32 delta = (*(f32 *)(self + 0x44) - *(f32 *)(object + 0x5C)) * *(f32 *)(object + 0x464);
        *(f32 *)(object + 0x24C) = delta;
        *(f32 *)(object + 0x254) = delta;
        *(f32 *)(object + 0x250) = delta;
    }
    func_003451C0(object, 5.2359867f);
    return 0;
}
