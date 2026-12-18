#include "common.h"
#include "m2c_macros.h"

_Bool func_001DA880(void *, s32, u8, s32);
u8 func_001DB6A4(void *, s32, s32 *);
_Bool func_001DB798(void *, s32);
s32 func_003185C0(void *, s32, s32, s32, u8);
void func_003194B4(void *, s32);
void func_0049A688(void *);
extern s8 D_0072C7A0;
extern M2C_UNK D_00771798;

void func_00319344(void *arg0, s32 arg1)
{
    /* matching device: align the output buffer to an EE quadword. */
    s32 sp[4] __attribute__((aligned(16)));
    s32 temp_t6;
    s32 temp_t6_2;
    char *var_s3;
    s32 var_s4;
    void *temp_t5;
    void *var_s1;

    var_s1 = arg0;
    var_s3 = arg0 + 0xC;
    var_s4 = arg1;
    if (D_0072C7A0 == 0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    if (func_001DA880(&D_00771798, M2C_FIELD(var_s1, s32 *, 0x10), 0, 0) != 0) {
        if (func_001DA880(&D_00771798, M2C_FIELD(var_s1, s32 *, 0xC), 0, 0) != 0) {
            func_001DB6A4(&D_00771798, M2C_FIELD(var_s1, s32 *, 0x10), sp);
            func_001DB798(&D_00771798, M2C_FIELD(var_s1, s32 *, 0x10));
            M2C_FIELD(var_s1, s32 *, 0x10) = -1;
            func_001DB6A4(&D_00771798, M2C_FIELD(var_s1, s32 *, 0xC), sp);
            func_001DB798(&D_00771798, M2C_FIELD(var_s1, s32 *, 0xC));
            M2C_FIELD(var_s1, s32 *, 0xC) = -1;
            if (sp[0] < 0) {
                M2C_FIELD(var_s1, s32 *, 8) = 3;
            } else {
                temp_t6 = M2C_FIELD(var_s1, s32 *, 0x40);
                temp_t5 = M2C_FIELD(((M2C_FIELD(var_s1, s32 *, 0x34) * 4) + var_s3), void **, 0x20);
                M2C_FIELD(var_s1, void **, 0x28) = temp_t5;
                M2C_FIELD(var_s1, s32 *, 0x4C) = func_003185C0(temp_t5,
                    M2C_FIELD(((u32)var_s1 + ((temp_t6 ^ 1) << 2)), s32 *, 0x38), 0x10,
                    M2C_FIELD(((u32)var_s1 + (temp_t6 << 2)), s32 *, 0x44),
                    M2C_FIELD(var_s1, u8 *, 0x62));
                temp_t6_2 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x28), s32 *, 0xC);
                M2C_FIELD(var_s1, s32 *, 0x54) = temp_t6_2;
                M2C_FIELD(var_s1, s32 *, 0x5C) = (s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x18), s32 *, 0x3C);
                if (temp_t6_2 != 0) {
                    func_003194B4(var_s1, var_s4);
                }
            }
        }
    }
}
