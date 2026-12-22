#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK (***func_002A8FFC(void *, M2C_UNK (**)(M2C_UNK **)))(M2C_UNK); /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_005319A8(); /* extern */
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK (*D_006F0A70)(M2C_UNK **);
extern M2C_UNK (*D_006F0A88)(M2C_UNK **);
extern M2C_UNK (*D_006F0DB8)(M2C_UNK **);
extern M2C_UNK (*D_006F0DC8)(M2C_UNK **);
extern M2C_UNK (*D_006F11C0)(M2C_UNK **);
extern M2C_UNK (*D_006F1250)(M2C_UNK **);
extern M2C_UNK (*D_006F1268)(M2C_UNK **);
extern M2C_UNK (*D_006F1280)(M2C_UNK **);
extern M2C_UNK (*D_006F12A0)(M2C_UNK **);
extern M2C_UNK (*D_006F12B8)(M2C_UNK **);
extern M2C_UNK (*D_006F12C8)(M2C_UNK **);
extern M2C_UNK (*D_006F12E0)(M2C_UNK **);
extern M2C_UNK (*D_006F12F8)(M2C_UNK **);
extern M2C_UNK (*D_006F1310)(M2C_UNK **);
extern M2C_UNK (*D_006F1320)(M2C_UNK **);
extern M2C_UNK (*D_006F13A0)(M2C_UNK **);
extern M2C_UNK (*D_006F13B0)(M2C_UNK **);
extern M2C_UNK (*D_006F1580)(M2C_UNK **);
extern M2C_UNK (*D_006F1600)(M2C_UNK **);
extern M2C_UNK (*D_006F1618)(M2C_UNK **);
extern M2C_UNK (*D_006F1630)(M2C_UNK **);
extern M2C_UNK (*D_006F1648)(M2C_UNK **);
extern M2C_UNK (*D_006F1660)(M2C_UNK **);
extern M2C_UNK (*D_006F1678)(M2C_UNK **);
extern M2C_UNK (*D_006F1690)(M2C_UNK **);
extern M2C_UNK (*D_006F16A8)(M2C_UNK **);
extern M2C_UNK (*D_006F16C0)(M2C_UNK **);
extern M2C_UNK (*D_006F16D8)(M2C_UNK **);
extern M2C_UNK (*D_006F16F0)(M2C_UNK **);
extern M2C_UNK (*D_006F17A0)(M2C_UNK **);

void func_00530158(void *arg0) {
    M2C_UNK *temp_a0;
    s32 var_s2;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg0;
    var_s2 = 5;
    do {
        M2C_FIELD(var_s1, s8 *, 0x4C) = 0;
        M2C_FIELD(var_s1, s8 *, 0x4D) = 0;
        M2C_FIELD(var_s1, s8 *, 0x4E) = 0;
        func_005319A8(M2C_FIELD(var_s1, M2C_UNK **, 0x48), 0, 0);
        var_s1 += 0x10;
    } while (--var_s2 >= 0);
    M2C_FIELD(var_s0, s32 *, 0x40) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3F) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3E) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3D) = 0;
    M2C_FIELD(var_s0, void **, 0) = 0;
    M2C_FIELD(var_s0, s32 *, 4) = 1;
    return;
}
