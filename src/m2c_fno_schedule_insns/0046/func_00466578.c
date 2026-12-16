/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8();
void func_00104470();
void func_0010CD14();
void func_0010EFE0();
s32 func_00468528();
extern M2C_UNK D_006BCF00;

void func_00466578(void *arg0) {
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BCF00);
        func_0010CD14(arg0 + 0x960);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x7B) = 0;
        M2C_FIELD(arg0, u8 *, 0x78) = 1U;
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        return;
    case -1:
        return;
    case 1:
        func_001043E8(arg0, func_00468528(arg0), 1);
        return;
    }
}
