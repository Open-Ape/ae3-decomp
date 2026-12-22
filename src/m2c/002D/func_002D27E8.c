#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

#ifdef VERSION_SCPS_15096
enum {
    RESOURCE_OFFSET = 0x61C,
    HANDLE_OFFSET = 0x624
};
#else
enum {
    RESOURCE_OFFSET = 0x620,
    HANDLE_OFFSET = 0x628
};
#endif

void func_002D27E8(void *arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_a0_2;
    M2C_UNK **temp_a0_3;
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    s32 temp_a0_4;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x54C);
    if (temp_a0 != NULL) {
        func_0038D4FC(temp_a0);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x54C);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x550);
    if (temp_a0_2 != NULL) {
        func_0038D4FC(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x550);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x554);
    if (temp_a0_3 != NULL) {
        func_0038D4FC(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x554);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            func_0041A3B0(temp_s0_3);
        }
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x54C) = NULL;
    M2C_FIELD(arg0, M2C_UNK ***, 0x550) = NULL;
    M2C_FIELD(arg0, M2C_UNK ***, 0x554) = NULL;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, HANDLE_OFFSET)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, HANDLE_OFFSET)));
    }
    temp_a0_4 = M2C_FIELD(arg0, s32 *, RESOURCE_OFFSET);
    if (temp_a0_4 != 0) {
        func_0036EDE8(temp_a0_4);
        M2C_FIELD(arg0, s32 *, RESOURCE_OFFSET) = 0;
    }
}
