#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00240674();                            /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0052A4E0();                  /* extern */
extern M2C_UNK D_006AFED8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFED8;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x130)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x130)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x134)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x134)));
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x170);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    func_00240674();
    func_0052A4E0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0029A074(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0029A114(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0029A1B4(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
