/* matching device: -fno-optimize-sibling-calls preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef void **Iterator;

struct Fn {};
typedef void (*SetEnabled)(void *, s32);

extern "C" {
    f32 func_0037A6E4(f32 *);
    void func_0037A738(f32 *, f32);
    Fn func_00525304(Iterator, Iterator, Fn);
    Fn func_005DFC8C(Iterator, Iterator, Fn);
    void func_005E4340(void *);
}

static inline Iterator FirstEnd(void *self)
{
    return M2C_FIELD(self, Iterator *, 0x170);
}

static inline Iterator SecondBegin(void *self)
{
    return M2C_FIELD(self, Iterator *, 0x178);
}

extern "C" void func_005E3ADC(u8 *self)
{
    void *slot = self + 0x190;
    f32 *timer = (f32 *)(self + 0x18C);
    f32 value;
    s32 enabled;

    func_0037A738((f32 *)(self + 0x188), 1.0f);
    func_0037A738(timer, 1.0f);
    value = func_0037A6E4(timer);
    enabled = 1;
    if (!(value < 0.1f)) {
        enabled = 0;
    }
    (*M2C_FIELD(self, SetEnabled **, 0x190))(slot, enabled);
    func_005E4340(self);
    func_005DFC8C(M2C_FIELD(self, Iterator *, 0x16C), FirstEnd(self), Fn());
    func_00525304(SecondBegin(self), M2C_FIELD(self, Iterator *, 0x17C), Fn());
}
