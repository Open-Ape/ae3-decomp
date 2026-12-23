/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_001043E8();
void func_00104434();
void func_00104470();
void func_00105618();
void func_00105634();
void func_00108A08(f32);
_Bool func_00108AB8();
void func_0010B1F0();
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14();
void func_0010CD9C();
void func_0010EFE0();
void func_00168838(f32, f32);
void func_0020AD90();
void entities_killKinds();
s32 func_00236878();
s32 func_00236908();
s32 func_00236928();
void func_0026CCF0(f32);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_0029023C(void *, s128, s128, void *, s32, s32);
void boss_DemoProxy_construct(void *);
extern M2C_UNK D_006BD1E0;

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void func_00465C80(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 temp_f21, duration;
    s128 temp_vf1, delta, xyPair, zwPair;
    s32 var_t6;
    void *var_a0;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {
    case -1:
    case 4:
        break;
    case 0:
        if (func_00108AB8() == 0) {
            func_001043E8(arg0, 0, 1);
        } else {
            func_00104470(arg0, 1);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BD1E0);
            func_0010CD14(arg0 + 0xA40);
            var_a0 = arg0 + 0x1140;
            if (M2C_FIELD(arg0, u8 *, 0x145) != 0) {
                /* matching device: constrain the lifetime of arg0. */
                __asm__("" : "+r"(arg0) :  : "memory");
                var_a0 = arg0 + 0x1E40;
            }
            func_0010CD14(var_a0);
            /* matching device: keep the fade constants after the call */
            __asm__ volatile("" ::: "memory");
            func_00168838(2.0f, 0.4f);
            func_00108A08(0.2f);
            M2C_FIELD(arg0, f32 *, 0x2A90) = 0;
            temp_f21 = M2C_FIELD(arg0, f32 *, 0x2A90);
            duration = 0.5f;
            M2C_FIELD(arg0, f32 *, 0x2A8C) = duration;
            M2C_FIELD(arg0, f32 *, 0x2A94) = (f32) (-M2C_FIELD(arg0, f32 *, 0x2A88) / duration);
            func_0010BCD0();
            func_0010B1F0(0);
            func_0026CDE0(0.8f);
            func_00105618();
            M2C_FIELD(arg0, f32 *, 0x6C) = 1.0f;
            func_0010CD9C(arg0 + 0x21C0);
            func_0010CD9C(arg0 + 0x2240);
            func_0010CD9C(arg0 + 0x22C0);
            func_0010CD9C(arg0 + 0x2340);
            func_0010CD9C(arg0 + 0x23C0);
            M2C_FIELD(arg0, f32 *, 0x2A78) = temp_f21;
            /* matching device: separate adjacent operations. */
            __asm__ volatile("" : : : "memory");
            M2C_FIELD(arg0, f32 *, 0x2A74) = 1.0f;
        }
        break;
    case 1: {
        /* matching device: t7 supplies zero for both pairs before receiving the low pair. */
        register s32 zero asm("t7") = 0;
        register s32 offset asm("t6") = 0x42480000;
        zwPair = EE_ppacw(zero, zero);
        xyPair = EE_ppacw(offset, zero);
        delta = (s128)__builtin_mips5900_ppacw((v4si)zwPair, (v4si)xyPair);
        temp_vf1 = M2C_FIELD(arg0, s128 *, 0xF0);
        func_0029023C(&M2C_FIELD(sp, s128 *, 0x0), EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(EE_vsub_xyzw(temp_vf1, EE_qmtc2_ni(delta))), 0, 0, 0);
        if (M2C_FIELD(sp, u8 *, 0x2C) != 0) {
            M2C_FIELD(arg0, s128 *, 0xF0) = M2C_FIELD(sp, s128 *, 0x0);
        }
        func_0026CE64(0.5f);
        func_00105634();
        func_0020AD90(&M2C_FIELD(sp, s32 *, 0x30), 4, 0, 0, 0);
        entities_killKinds(M2C_FIELD(sp, s32 *, 0x30));
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 3.0f;
    }
        /* fallthrough */
    case 2:
        func_0010CD14(arg0 + 0x1240);
        if ((func_00236908() != 0) || (func_00236928() != 0) || (func_00236878() != 0)) {
            func_0010BC58();
            func_00104434(arg0, 4);
        } else {
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
            func_0026CCF0(0.5f);
            func_00105618();
        }
        break;
    case 3:
        func_00105634();
        boss_DemoProxy_construct(_Znwj(0xD0));
        break;
    }
}
