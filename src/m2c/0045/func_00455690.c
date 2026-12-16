#include "common.h"
#include "m2c_macros.h"

s32 func_00221668();
void func_0028552C(void *, s128, void *, M2C_UNK, f32);
void func_002855C4(void *, s128, s128, void *, u8);
void func_0029023C(void *, s128, s128, s32, s32, s32);
void func_0044BE94();

void func_00455690(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s1;
    s32 var_s1_2;

    if (M2C_FIELD(arg0, _Bool *, 0x1B4) != 0) {
        M2C_FIELD(arg0, s8 *, 0x1B5) = 0;
        M2C_FIELD(arg0, _Bool *, 0x1B6) = 0;
        func_0029023C(sp, M2C_FIELD(arg0, s128 *, 0x130), M2C_FIELD(arg0, s128 *, 0x140), 0, 0, 0);
        if (M2C_FIELD(sp, u8 *, 0x2C) == 0) {
            func_002855C4((sp + 0x30), M2C_FIELD(arg0, s128 *, 0x130), M2C_FIELD(arg0, s128 *, 0x140), arg0, 4);
            var_s1 = 0;
            if (M2C_FIELD(sp, s32 *, 0x34) > 0) {
                do {
                    temp_t7 = var_s1 * 8;
                    var_s1 += 1;
                    if (func_00221668(*(s32 *)(temp_t7 + M2C_FIELD(sp, s32 *, 0x30))) != 0) {
                        M2C_FIELD(arg0, _Bool *, 0x1B5) = 1;
                    }
                } while (var_s1 < M2C_FIELD(sp, s32 *, 0x34));
            }
            func_0028552C((sp + 0x40), M2C_FIELD(arg0, s128 *, 0x140), arg0, 4, M2C_FIELD(arg0, f32 *, 0x254));
            var_s1_2 = 0;
            if (M2C_FIELD(sp, s32 *, 0x44) > 0) {
                do {
                    temp_t7_2 = var_s1_2 * 8;
                    var_s1_2 += 1;
                    if (func_00221668(*(s32 *)(temp_t7_2 + M2C_FIELD(sp, s32 *, 0x40))) != 0) {
                        M2C_FIELD(arg0, _Bool *, 0x1B6) = 1;
                    }
                } while (var_s1_2 < M2C_FIELD(sp, s32 *, 0x44));
            }
            func_0044BE94((sp + 0x40));
            func_0044BE94((sp + 0x30));
        }
    }
}
