#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002465D0();                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1C20;
extern M2C_UNK D_006B1C40;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1C20;
    var_s0 = arg0;
    func_002465D0(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0x2E4), void **, 4), s32 *, 8));
    M2C_FIELD(var_s0, M2C_UNK **, 0x54) = &D_006B1C40;
    func_003214CC((u8 *)var_s0 + 0x54);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005820C8(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00582130(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
