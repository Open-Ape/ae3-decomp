/* matching device: -fno-optimize-sibling-calls keeps the final call and epilogue. */
#include "common.h"
#include "m2c_macros.h"
f32 func_00331948(void *);
typedef float v4sf __attribute__((vector_size(16)));
v4sf func_00331AA8(void *);
f32 func_00332060(void *);
void func_00355794(void *);
void func_0035669C(void *);
s128 func_0044C3C8(s128, f32);
u128 func_0047DACC(u128, f32);

void func_003556BC(void *arg0) {
    /* matching device: pin the vector in s1 across the scalar call. */
    register v4sf var_s1 asm("s1");
    void *var_s2;
    void *var_s0;

    var_s0 = arg0;
    func_00331AA8(arg0);
    var_s2 = var_s0 + 0xD0;
    func_00331948(var_s0 + 0x40);
    M2C_FIELD(var_s0, s128 *, 0x10) = func_0044C3C8(M2C_FIELD(var_s0, s128 *, 0x10), 1.0f);
    var_s1 = func_00331AA8(var_s0 + 0x60);
    /* matching device: keep the vector live while setting up the float argument. */
    asm("" : "+r"(var_s1));
    func_0047DACC((u128)var_s1, func_00331948(var_s0 + 0xA0));
    func_00332060(var_s0 + 0xE0);
    func_00332060(var_s0 + 0xFC);
    func_00332060(var_s0 + 0x118);
    func_00332060(var_s0 + 0x134);
    func_00332060(var_s0 + 0x150);
    func_00332060(var_s0 + 0x16C);
    func_00355794(var_s2);
    func_00331AA8(var_s0 + 0x190);
    func_00331948(var_s0 + 0x1D0);
    func_00331AA8(var_s0 + 0x1F0);
    func_00331948(var_s0 + 0x230);
    func_0035669C(var_s0);
}
