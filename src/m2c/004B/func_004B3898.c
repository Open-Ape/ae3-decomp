#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_0018B238();                         /* extern */
M2C_UNK func_00196230();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7E78;

void func_004B3898(void *arg0) {
    s32 temp_t6;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7E78;
    var_s1 = arg0 + 0xA0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0xAB8);
    if (temp_t6 != 0) {
        func_0018B238(temp_t6);
    }
    func_0018A634();
    func_00196230(var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
}
