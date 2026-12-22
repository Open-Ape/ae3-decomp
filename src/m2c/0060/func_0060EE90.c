#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_00378B88(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0060E9A4(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B6BD0;

void func_0060EE90(void *arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6BD0;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x128);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x12C));
    func_0060E9A4(arg0 + 0x110);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
