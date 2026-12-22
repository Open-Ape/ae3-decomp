#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344728();                      /* extern */
M2C_UNK func_003466E4();    /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3358;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void **temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3358;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s8 *, 0x850) = 0;
    func_003466E4(temp_s0, 0, 0);
    func_00344728(temp_s0);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x48);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0x14)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_005A655C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_005A65E0(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
