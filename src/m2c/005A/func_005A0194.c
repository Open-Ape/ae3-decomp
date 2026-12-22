#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_00352A6C();                      /* extern */
M2C_UNK func_00356ECC();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern u8 D_00697218;
extern void *D_0069721C;
extern M2C_UNK D_006B3188;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    *arg0 = &D_006B3188;
    var_s0 = arg0;
    D_00697218 = 0;
    D_0069721C = NULL;
    func_00352A6C((u8 *)arg0 + 0x9C);
    func_00356ECC((u8 *)var_s0 + 0x80);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005A0140(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_005A0194(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
