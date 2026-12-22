#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323730();                  /* extern */
M2C_UNK func_0032ABCC();                      /* extern */
M2C_UNK func_00350A30();                /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00580FC4();                      /* extern */
extern void *D_00697174;
extern M2C_UNK D_006B2750;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    void **var_s1;

    var_s1 = &D_00697174;
    var_s0 = arg0;
    *var_s0 = &D_006B2750;
    func_00350A30(1, D_00697174 != NULL);
    if (D_00697174 == NULL) {
        goto block_2;
    }
    func_0032ABCC(D_00697174);
    D_00697174 = NULL;
block_2:
    func_00580FC4((u8 *)var_s0 + 0x30);
    func_00323730(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_00592B04(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00592B74(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
