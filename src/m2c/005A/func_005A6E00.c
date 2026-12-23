#include "common.h"
#include "m2c_macros.h"

s32 func_00325E2C(void *);
void *func_00326030(s32);
s32 func_003439A0(void *, s32);
void func_003451C0(void *, f32);
void func_003455A4(u8 *, f32, f32);
s32 func_00351218(void *);
s32 func_005A6F00(void *);
extern void *D_00697CF4;
extern const s32 D_007100C8[2];

s32 func_005A6E00(void *arg0) {
    f32 angle;
    f32 scale;
    s32 status;
    s32 result;
    s32 value;
    void *current;
    void *actor;

    actor = M2C_FIELD(arg0, void **, 0x20);
    angle = M2C_FIELD(D_00697CF4, f32 *, 0x24);
    scale = M2C_FIELD(D_00697CF4, f32 *, 0x28);
    status = func_005A6F00(arg0);
    /* matching device: set up a1 before branching on the first result. */
    register s32 mode asm("a1") = 2;
    __asm__("" : "+r"(mode));
    result = status;

    if (status == 0) {
        if (func_003439A0(actor, mode) == 0) {
            M2C_FIELD(arg0, s32 *, 0x2C) = (s32) D_007100C8[0];
            M2C_FIELD(arg0, s32 *, 0x38) = 4;
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_007100C8[1];
            return func_00351218(arg0);
        }
        func_003455A4(actor, scale, angle);
        func_003451C0(actor, 6.2831845f);
        current = M2C_FIELD(arg0, void **, 0x20);
        if (func_00325E2C(current) != 0) {
            value = (s32)func_00326030((s32)current);
        } else {
            value = 0;
        }
        return value;
    }
    return result;
}
