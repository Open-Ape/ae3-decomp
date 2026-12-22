#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010ACA8(void *);                      /* extern */
M2C_UNK func_0010B334(M2C_UNK **);                  /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK (*D_006A3568)();

void func_0044A238(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;

    func_00103DD8(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x140);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x460);
    M2C_FIELD(arg0, M2C_UNK ***, 0x140) = NULL;
    if (temp_s0_2 != NULL) {
        func_0010B334(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x460) = NULL;
    func_0010ACA8(arg0 + 0x1B0);
    func_0010CD9C(arg0 + 0x9C0);
}
