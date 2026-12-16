/* matching device: -fno-schedule-insns */
#include "common.h"
#include "m2c_macros.h"
void func_0038D9CC();
void func_0038DBF8(s32, M2C_UNK, f32);
void func_0038EFC8(s32, f32);

void func_004E5238(void *arg0) {
    f32 var_f2;

    if ((M2C_FIELD(arg0, u8 *, 0x30) | M2C_FIELD(arg0, u8 *, 0x31)) != 0) {
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
        func_0038EFC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, f32 *, 0x20));
    }
    if ((M2C_FIELD(arg0, u8 *, 0x30) ^ 1) & (M2C_FIELD(arg0, u8 *, 0x31) ^ 1)) {
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 4), 8);
        func_0038EFC8(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, f32 *, 0x24));
    }
    func_0038D9CC(M2C_FIELD(arg0, s32 *, 8), 8);
    func_0038EFC8(M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, f32 *, 0x28));
    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0xC), 8);
    func_0038EFC8(M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, f32 *, 0x2C));
    if (M2C_FIELD(arg0, u8 *, 0x30) != 0) {
        var_f2 = 1.0f;
        M2C_FIELD(arg0, f32 *, 0x34) *= 1.086f;
        if (M2C_FIELD(arg0, f32 *, 0x34) >= var_f2) {
            M2C_FIELD(arg0, f32 *, 0x34) = var_f2;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x31) != 0) {
        var_f2 = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x34) *= 0.913f;
        if (M2C_FIELD(arg0, f32 *, 0x34) <= var_f2) {
            M2C_FIELD(arg0, f32 *, 0x34) = var_f2;
        }
    }
    func_0038DBF8(M2C_FIELD(arg0, s32 *, 8), 0, M2C_FIELD(arg0, f32 *, 0x34));
    __typeof__(M2C_FIELD(arg0, f32 *, 0x34)) localArg2 = M2C_FIELD(arg0, f32 *, 0x34);
    __typeof__(M2C_FIELD(arg0, s32 *, 0xC)) localArg0 = M2C_FIELD(arg0, s32 *, 0xC);
    func_0038DBF8(localArg0, 0, localArg2);
}
