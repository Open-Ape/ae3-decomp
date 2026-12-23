#include "common.h"
#include "m2c_macros.h"

void func_002BE08C(void);
void func_002BE0A8(void);
void Octaword_fromText(void *, void *);
s32 func_00362178(void *);
void *func_0038AA78(void *, s32);
M2C_UNK func_0038DA38(s32, s32, M2C_UNK);
void func_0038F028(s32, s32, f32);
extern M2C_UNK D_00699D38;
extern M2C_UNK D_006F96F8;
extern M2C_UNK D_006F9708;

void func_002BE974(void *arg0, s32 arg1, void *arg2) {
    u8 sp[32];
    s32 temp_t7;
    void *temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        temp_s0 = arg2 + (M2C_FIELD(arg0, s32 *, 0x68) << 5);
        func_0038F028(arg1, M2C_FIELD(temp_s0, s32 *, 0x10), (f32) M2C_FIELD(temp_s0, s32 *, 0x18));
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x18) + 1;
        M2C_FIELD(temp_s0, s32 *, 0x18) = temp_t7;
        if (temp_t7 >= M2C_FIELD(temp_s0, s32 *, 0x14)) {
            M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
        }
        func_0038DA38(arg1, M2C_FIELD((void *)((M2C_FIELD(arg0, u32 *, 0x68) << 5) + (u32)arg2), s32 *, 0x10), 8);
        func_0038DA38(arg1, M2C_FIELD(arg2, s32 *, 0), 8);
        func_0038DA38(arg1, M2C_FIELD(arg2, s32 *, 0x20), 8);
        if (func_0038AA78(&D_00699D38, 0) == (void *)3) {
            M2C_FIELD(arg0, s32 *, 0x68) = 0;
            Octaword_fromText(sp, &D_006F96F8);
            func_00362178(sp);
        }
        if (func_0038AA78(&D_00699D38, 0) == (void *)4) {
            M2C_FIELD(arg0, s32 *, 0x68) = 1;
            Octaword_fromText(sp, &D_006F96F8);
            func_00362178(sp);
        }
        if ((func_0038AA78(&D_00699D38, 0) == (void *)5) || (func_0038AA78(&D_00699D38, 0) == (void *)9)) {
            if (M2C_FIELD(arg0, s32 *, 0x68) == 0) {
                func_002BE08C();
            } else {
                func_002BE0A8();
            }
            Octaword_fromText(sp, &D_006F9708);
            func_00362178(sp);
        }
    }
}
