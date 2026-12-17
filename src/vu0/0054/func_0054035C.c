#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
extern s32 D_0073FF3C;
extern f32 D_0073FF40, D_0073FF44;

void func_0020BD78(void *, s32, f32);
s32 func_0020BC3C(s32, s32, f32);
int func_003216BC(void);

/* matching device: inline both packed coordinate pairs so the VU addition can overlap the stores. */
static inline __attribute__((always_inline)) void set_view(void *self, f32 y, f32 z) {
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, z);
    s128 origin = m2c_ee_ppacw(zw, xy);
    s128 offsetXY = m2c_ee_ppacw_bits(10.0f, 0.0f);
    s128 offsetZW = m2c_ee_ppacw_bits(0.0f, -500.0f);
    s128 offset = m2c_ee_ppacw(offsetZW, offsetXY);
    void *camera = M2C_FIELD(self, void **, 0xC);
    v4sf end = __builtin_mips5900_vadd(15, (v4sf)origin, (v4sf)offset, (v4sf)origin);
    M2C_FIELD(camera, v4sf *, 0x40) = end;
    M2C_FIELD(camera, s128 *, 0x30) = origin;
}

void func_0054035C(void *self) {
    if (!M2C_FIELD(self, _Bool *, 0x10)) {
        if (M2C_FIELD(self, _Bool *, 5)) {
            M2C_FIELD(self, _Bool *, 0x10) = 1;
            func_0020BD78((u8 *)self + 0x20, 0, 1.0f);
            /* matching device: keep the activation call on the shared return path. */
            __asm__ volatile ("" ::: "memory");
        }
    } else if (!D_0073FF3C) {
        _Bool active = M2C_FIELD(self, _Bool *, 5);
        set_view(self, 71.4f, -240.0f);
        if (!active) {
            func_0020BC3C(func_003216BC(), 0, 0.5f);
            M2C_FIELD(self, _Bool *, 0x10) = 0;
        }
    } else {
        _Bool active = M2C_FIELD(self, _Bool *, 5);
        set_view(self, D_0073FF44 * 0.125f + 71.4f, -240.0f - D_0073FF40 * 1.6f);
        if (!active) {
            func_0020BC3C(func_003216BC(), 0, 1.0f);
            M2C_FIELD(self, _Bool *, 0x10) = 0;
        }
    }
}
