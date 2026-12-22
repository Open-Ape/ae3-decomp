#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018AED8();                         /* extern */
M2C_UNK func_00378190();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_006060C8(); /* static */
extern s32 D_006B6530;
extern s32 D_006B6534;
extern M2C_UNK D_006B6658;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6658;
    var_s0 = arg0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
    if (temp_t6 == 0) {
        goto block_2;
    }
    func_0018AED8(temp_t6);
block_2:
    D_006B6534 -= 1;
    func_006060C8((u8 *)var_s0 + 0x48, var_s0, &D_006B6530);
    func_00378190(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_006044FC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00604568(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
