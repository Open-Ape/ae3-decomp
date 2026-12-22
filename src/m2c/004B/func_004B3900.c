#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_0018B238();                         /* extern */
M2C_UNK func_00196230();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7E78;

void func_004B3900(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    s32 temp_t6;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7E78;
    var_s1 = (u8 *)arg0 + 0xA0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xAB8);
    if (temp_t6 == 0) {
        goto block_2;
    }
    func_0018B238(temp_t6);
block_2:
    func_0018A634();
    func_00196230(var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
