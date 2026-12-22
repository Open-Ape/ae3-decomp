#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0010B334();                      /* extern */
M2C_UNK (***func_00271764())(M2C_UNK);              /* extern */
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));      /* extern */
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

void func_0045A334(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    var_s0 = arg0;
    *var_s0 = &D_006A4220;
    func_0010B334((u8 *)arg0 + 300);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
