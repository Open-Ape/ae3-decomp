#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the mode tests and position updates. */
struct Display_00125F60 {
    u8 pad[0x20];
    f32 x, y, target;
    s32 mode;
    u8 pad30[4];
    f32 step;
    u8 active, enabled;
};

extern "C" {
extern s32 D_00631A70;
extern QuadwordPair D_006C6270;
extern char D_006C6290[];
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
s32 func_001E8D68(const char *, s32);
void func_001E744C(void *, s32);
void func_001E7708(void *, m2c_ee_v4si);
void func_001E7510(void *, m2c_ee_v4si);
void func_001E3F58(void *, s32);
void func_001E3F64(void *, s32);
}

extern "C" void func_00125F60(Display_00125F60 *self, s32 mode, const char *key, u8 simple, f32 y)
{
    self->mode = mode;
    self->y = y * 512.0f;
    self->x = 768.0f;
    self->step = 0.16f;
    /* matching device: load the handle after the position and step stores. */
    if ((u8)func_0037052C(*(volatile s32 *)&D_00631A70))
        func_001F0268((void *)func_003704E8(D_00631A70));
    self->active = 0;
    if (mode) {
        if (simple)
            D_00631A70 = func_001E8D68(D_006C6290, (s32)key);
        else {
            QuadwordPair desc = D_006C6270;
            D_00631A70 = func_001E8BE8(D_006C6290, key, desc);
        }
        func_001E744C((void *)func_003704E8(D_00631A70), 1);
        func_001E7708((void *)func_003704E8(D_00631A70),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.8f, 0.7f, 1, 0));
        func_001E7510((void *)func_003704E8(D_00631A70),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(1.5f, 0, 0, 0));
        func_001E3F58((void *)func_003704E8(D_00631A70), 80);
        func_001E3F64((void *)func_003704E8(D_00631A70), 3);
        if (mode == 2) {
            if (self->enabled)
                self->active = 1;
            self->target = 32.0f;
        } else if (mode == 1) {
            self->target = 372.0f;
        }
    }
}
