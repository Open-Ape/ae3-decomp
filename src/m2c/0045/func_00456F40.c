#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0010D608(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0023F9A0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK (***func_00271764())(M2C_UNK);              /* extern */
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));      /* extern */
extern M2C_UNK (*D_006A2E98)(M2C_UNK **);
extern M2C_UNK D_006A3280;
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

void func_00456F40(M2C_UNK (***arg0)(M2C_UNK)) {
    M2C_UNK (***var_s0)(M2C_UNK);

    M2C_FIELD(arg0, M2C_UNK (***)(M2C_UNK *), 0) = &D_006A3F20;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x2F0) = &D_006A3280;
    func_0010D608((u8 *)arg0 + 0x270);
    func_0010D608((u8 *)var_s0 + 0x1F0);
    func_0010D608((u8 *)var_s0 + 0x170);
    func_0023F9A0((u8 *)var_s0 + 0x128);
    func_00103CE8(var_s0);
    func_0041A3B0(var_s0);
    return;
}
