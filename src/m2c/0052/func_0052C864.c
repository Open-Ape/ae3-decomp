#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_0029AD28();                  /* extern */
M2C_UNK (***func_002A8FFC(void *, M2C_UNK (**)(M2C_UNK **)))(M2C_UNK); /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00388608();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AFF38;
extern M2C_UNK D_006B00E0;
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

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B00E0;
    func_00388608((u8 *)arg0 + 0x1B0);
    *var_s0 = &D_006AFF38;
    func_0029AD28(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0052C81C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0052C864(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
