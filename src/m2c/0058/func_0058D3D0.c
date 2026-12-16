#include "common.h"
#include "m2c_macros.h"

void func_00168AD8(f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_00346498(void *, f32);
void func_00349B50();
s32 func_00350FA8();
extern f32 D_00635484;
extern M2C_UNK D_0070BC00;
extern M2C_UNK D_0070BC10;
extern M2C_UNK D_0070BC28;

void func_0058D3D0(void *arg0) {
    /* matching device: keep the resource name buffer quadword aligned. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *name;
    s32 enabled;
    void *obj;

    obj = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(obj, s32 *, 0x840) = 0x20;
    func_00345520(obj, -156.0f);
    enabled = func_00343800(obj);
    M2C_FIELD(arg0, s8 *, 0x198) = enabled;
    if (enabled != 0) {
        name = &D_0070BC00;
        func_00346498(obj, 42.0f);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x194), _Bool *, 0x81) = 1;
        M2C_FIELD(obj, s32 *, 0x48C) = (s32) (M2C_FIELD(obj, s32 *, 0x48C) & ~0x20);
    } else {
        name = &D_0070BC28;
    }
    func_00350FA8(sp, name);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(obj), sp, 5, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_00349B50(obj + 0x3D0, &D_0070BC10);
    func_00168AD8(1.0f, 0.4f);
    M2C_FIELD(arg0, s32 *, 0x19C) = (s32) (D_00635484 * 33.499996f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (D_00635484 * 17.499998f * 0.016666666f);
}
