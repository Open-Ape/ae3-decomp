#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002224E0();                      /* extern */
M2C_UNK func_002291DC();                      /* extern */
M2C_UNK func_002A7AF8();                         /* extern */
M2C_UNK func_002A8B74();                      /* extern */
M2C_UNK func_00388608();                      /* extern */
M2C_UNK func_0041A3B0();                         /* extern */
M2C_UNK func_004EB550();                    /* extern */
M2C_UNK func_004EB584();           /* static */
extern M2C_UNK D_006AE540;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 temp_t6;
    s32 var_s0;
    void *var_s1;

    var_s1 = arg0;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006AE540;
    func_002224E0(arg0 + 0x24);
    var_s0 = M2C_FIELD(var_s1, s32 *, 0x38);
    if (var_s0 != 0) {
        func_002A7AF8(var_s0);
        func_0041A3B0(var_s0);
    }
    M2C_FIELD(var_s1, s32 *, 0x38) = 0;
    func_00388608(var_s1 + 0x34);
    func_004EB584(M2C_FIELD(var_s1, s32 *, 0x18), M2C_FIELD(var_s1, s32 *, 0x1C), 0);
    temp_t6 = M2C_FIELD(var_s1, s32 *, 0x18);
    func_004EB550(temp_t6, ((s32) (M2C_FIELD(var_s1, s32 *, 0x20) - temp_t6) >> 2) * 0xAAAAAAAB);
    func_002291DC(var_s1 + 0x14);
    func_002A8B74(var_s1 + 0xC);
    if (release)
        func_0041A3B0((s32) var_s1);
}

void func_004EB8F0(void *arg0) {
    destroy(arg0, 0);
}

void func_004EB998(void *arg0) {
    destroy(arg0, 1);
}

void func_004EB4A8(void *arg0) {
    destroy(arg0, 0);
}
