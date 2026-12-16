#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
void func_0031AD24();
void func_0031AE68();
M2C_UNK func_0031AF8C(s32, M2C_UNK *, M2C_UNK, f32);
void *func_0031B13C();
s32 func_0031B15C();
void *func_003327B0();
void func_00344534();
extern M2C_UNK D_0070F650;

void func_00339970(void *arg0) {
    u8 sp[0x90] __attribute__((aligned(16)));
    void *var_s0;
    void *var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = (sp + 0x80);
    var_s2 = (sp + 0x40);
    func_00344534(M2C_FIELD(arg0, s32 *, 0x6C), 1);
    func_003327B0((sp + 0x20), &D_0070F650);
    *(Key *)sp = *(const Key *)(sp + 0x20);
    func_0031AD24(var_s0);
    {
        /* matching device: keep the a2 argument live during call setup. */
        __typeof__(var_s0) arg = var_s0;
        __asm__("" : "+r"(arg));
        func_0031AE68(var_s2, sp, arg);
    }
    func_0031AF8C(func_0031B15C(func_0031B13C(M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 4), void **, 4), s32 *, 8))), var_s2, 5, 1.0f);
}
