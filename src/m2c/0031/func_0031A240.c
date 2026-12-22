#include "common.h"
#include "m2c_macros.h"

/* The stream object has no 256-byte path and 16 bytes less before it in the Japanese version. */
#ifdef VERSION_SCPS_15096
#define STREAM(offset) ((offset) - 0x110)
#else
#define STREAM(offset) (offset)
#endif

void *func_0028A31C(void);
s32 func_0028A4B0(void *, s32);
s64 func_0031A514(void);
s32 func_00408E90(void *);
M2C_UNK func_00319F14(void *, s32, s32, s32);

void func_0031A240(void *arg0, s32 arg1) {
    s32 temp_t4;
    s32 temp_t7;
    s32 temp_t7_2;
    void *temp_s0;
    void *temp_s2;

    temp_s2 = arg0 + STREAM(0x190);
    if (arg1 >= M2C_FIELD(arg0, s32 *, STREAM(0x1F8))) {
        if (func_00408E90(temp_s2) == 0) {
            temp_s0 = func_0028A31C();
            func_0031A514();
            func_00319F14(temp_s2, func_0028A4B0(temp_s0, M2C_FIELD(((M2C_FIELD(arg0, s32 *, STREAM(0x1F0)) * 4) + arg0), s32 *, STREAM(0x1D8))), M2C_FIELD(arg0, s32 *, STREAM(0x20C)), M2C_FIELD(arg0, s32 *, STREAM(0x1FC)) == 1);
            temp_t7 = M2C_FIELD(arg0, s32 *, STREAM(0x1F0)) + 1;
            M2C_FIELD(arg0, s32 *, STREAM(0x1F0)) = temp_t7;
            if (temp_t7 >= 3) {
                M2C_FIELD(arg0, s32 *, STREAM(0x1F0)) = 0;
            }
            M2C_FIELD(arg0, s32 *, STREAM(0x1F8)) = (s32) (M2C_FIELD(arg0, s32 *, STREAM(0x1F8)) + 2);
        } else {
            M2C_FIELD(arg0, s32 *, STREAM(0x200)) = -1;
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, STREAM(0x1F4));
    temp_t4 = temp_t7_2 + 1;
    if (temp_t7_2 != M2C_FIELD(arg0, s32 *, STREAM(0x1F0))) {
        s32 value = M2C_FIELD(((temp_t7_2 * 4) + arg0), s32 *, STREAM(0x1D8));
        M2C_FIELD(arg0, s32 *, STREAM(0x1F4)) = temp_t4;
        M2C_FIELD(arg0, s32 *, STREAM(0x200)) = value;
        if (temp_t4 >= 3) {
            M2C_FIELD(arg0, s32 *, STREAM(0x1F4)) = 0;
        }
    }
}
