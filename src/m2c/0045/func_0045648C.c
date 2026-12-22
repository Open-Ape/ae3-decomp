#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103F8C(M2C_UNK (***)(M2C_UNK), s32); /* extern */
M2C_UNK (***func_00271764())(M2C_UNK);              /* extern */
extern M2C_UNK (*D_006A2E98)(M2C_UNK **);
extern M2C_UNK (*D_006A3D70)(M2C_UNK **);
extern M2C_UNK (*D_006A3E10)(M2C_UNK **);
extern M2C_UNK (*D_006A3E58)(M2C_UNK **);
extern M2C_UNK (*D_006A3F20)(M2C_UNK **);
extern M2C_UNK (*D_006A3F68)(M2C_UNK **);
extern M2C_UNK (*D_006A3FC8)(M2C_UNK **);
extern M2C_UNK (*D_006A40C0)(M2C_UNK **);
extern M2C_UNK (*D_006A4108)(M2C_UNK **);
extern M2C_UNK (*D_006A4190)(M2C_UNK **);
extern M2C_UNK (*D_006A41D8)(M2C_UNK **);
extern M2C_UNK (*D_006A4220)(M2C_UNK **);

void func_0045648C(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    var_s0 = arg0;
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x124));
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x128));
    return;
}
