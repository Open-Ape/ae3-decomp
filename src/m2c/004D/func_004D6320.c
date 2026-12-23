#include "common.h"
#include "m2c_macros.h"
void func_001656F4();
void func_00202DE8(f32, f32);
void func_0020318C();
void *func_00207C08();
unsigned char func_00207F84(void);
void entities_setRunningKinds();
void func_0020C2D8();
void func_0020C5CC();
void func_0022E20C();
void func_0026CD6C(f32);
void func_0026CF50(f32);
void func_0026CF7C(f32);
s32 func_00362178();
s32 func_004D833C();
s32 func_004D9048();
void *func_004D9100();
typedef struct { u128 lo, hi; } Key;
extern Key D_006DF050;
extern s8 D_0072D3D0;
extern s32 D_00772100;

s32 func_004D6320(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_v0;
    s32 temp_v0_2;
    /* matching device: pin var_t7 to its original register. */
    register s32 var_t7 asm("t7");

    if (M2C_FIELD(arg0, _Bool *, 8) != 0) {
        M2C_FIELD(arg0, u8 *, 8) = 0U;
        if (func_00207F84() != 0) {
            func_0026CF50(0.2f);
        } else {
            func_0026CD6C(1e-7f);
            func_0026CF7C(0.6f);
            *(Key *)sp = D_006DF050;
            func_00362178(sp);
            func_00202DE8(1.0f, 0.2f);
        }
        func_0020318C();
    }
    if (D_0072D3D0 == 0) {
        D_0072D3D0 = 1;
        D_00772100 = 0;
    }
    temp_v0 = func_004D833C(&D_00772100);
    if (temp_v0 != 0) {
        func_0020C2D8(M2C_FIELD(arg0, s32 *, 4), temp_v0);
    }
    temp_v0_2 = (s32)func_004D9100(arg0);
    var_t7 = temp_v0_2;
    if (temp_v0_2 == 0) {
        if (func_004D9048(arg0) != 0) {
            var_t7 = (s32)func_00207C08(M2C_FIELD(arg0, s32 *, 4));
            /* matching device: constrain the lifetime of var_t7. */
            __asm__("" : "+r"(var_t7));
        } else {
            entities_setRunningKinds(-1);
            func_001656F4(0);
            func_0020C5CC(1);
            func_0022E20C();
            var_t7 = 0;
        }
    }
    return var_t7;
}
