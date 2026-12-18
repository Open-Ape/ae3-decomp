#include "common.h"
#include "m2c_macros.h"

extern void func_002478EC(void **);
extern void func_00247A9C(void *, s128, s128, s128, s128);
extern void func_00247D3C(void *, s128, s128, s32, f32);
extern void func_00247D84(void *, s128, s128, f32);
extern void func_002480B8(void *, s128, s128, s128, f32);
extern s128 D_00649110;
extern s8 D_0072C6C8;
extern void *D_0072C6E0;

void func_00109344(void *self)
{
    void *manager;

    if (!D_0072C6C8) {
        func_002478EC(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    manager = &D_0072C6E0;
    /* matching device: materialize the common receiver before dispatch. */
    __asm__("" : "+r"(manager));

    switch (M2C_FIELD(self, s32 *, 0x78)) {
    case 0:
        func_00247D84(manager, M2C_FIELD(self, s128 *, 0x50), D_00649110, 1.0f);
        return;
    case 1: {
        s128 second = M2C_FIELD(self, s128 *, 0x60);
        s128 first = M2C_FIELD(self, s128 *, 0x50);
        func_002480B8(manager, first, second, D_00649110, M2C_FIELD(self, f32 *, 0x70));
        return;
    }
    case 2:
        func_00247D3C(manager, M2C_FIELD(self, s128 *, 0x50), D_00649110, 0, M2C_FIELD(self, f32 *, 0x70));
        return;
    case 3: {
        s128 second = M2C_FIELD(self, s128 *, 0x60);
        func_00247A9C(manager, M2C_FIELD(self, s128 *, 0x50), D_00649110, second, D_00649110);
        return;
    }
    }
}
