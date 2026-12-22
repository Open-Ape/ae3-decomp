#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_00325A74();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1B28;

void func_0058091C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    void *temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1B28;
    var_s0 = arg0;
    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0x41C);
    M2C_FIELD(temp_t7, s32 *, 0xE0) = 0;
    M2C_FIELD(temp_t7, s32 *, 0xD8) = 0;
    func_00325A74(arg0);
    func_0041A3B0(var_s0);
    return;
}
