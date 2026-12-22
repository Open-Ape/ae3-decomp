#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00351358();                      /* extern */
M2C_UNK func_0035377C();                      /* extern */
M2C_UNK func_00353C48();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1C68;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1C68;
    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_00353C48(arg0 + 0x40);
    M2C_FIELD(temp_s1, s8 *, 0x850) = 0;
    func_0035377C(arg0 + 0x50);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
    return;
}

void func_00325A74(void *arg0) {
    destroy(arg0, 0);
}

void func_00325AD4(void *arg0) {
    destroy(arg0, 0);
}

void func_00325B34(void *arg0) {
    destroy(arg0, 1);
}
