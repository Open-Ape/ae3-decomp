#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C();          /* extern */
void *func_0016533C();                     /* extern */
M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_0033A980();             /* extern */
M2C_UNK func_00349CB8();                /* extern */
M2C_UNK func_00351358();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1F20;
extern M2C_UNK D_006B1F40;

static inline __attribute__((always_inline)) void destroy(M2C_UNK *arg0, int release) {
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    void *temp_t7;
    void *temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1F20;
    var_s0 = arg0;
    var_s1 = (M2C_UNK *)((u8 *)arg0 + 0x42);
    func_0016525C(var_s1, 0);
    temp_v0 = func_0016533C(var_s1);
    temp_t7 = M2C_FIELD(var_s0, void **, 0x20);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_t7, s32 *, 0x84C) = 0;
    func_00349CB8(temp_t7 + 0x3D0, 0);
    func_0033A980(M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s0, void **, 0x20), void **, 0x2E4), void **, 4), -1);
    M2C_FIELD(var_s0, M2C_UNK **, 0x70) = &D_006B1F40;
    func_003214CC((u8 *)var_s0 + 0x70);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0058951C(M2C_UNK *arg0) {
    destroy(arg0, 0);
}

void func_005895C0(M2C_UNK *arg0) {
    destroy(arg0, 1);
}
