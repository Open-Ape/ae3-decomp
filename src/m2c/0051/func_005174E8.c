#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051BEFC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BF70(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BFE0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C050(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C0B8(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C144(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C4FC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);
extern M2C_UNK (*D_006A4470)(M2C_UNK **);
extern M2C_UNK (*D_006A4508)(M2C_UNK **);
extern M2C_UNK (*D_006A4B48)(M2C_UNK **);
extern M2C_UNK (*D_006AF7B8)(M2C_UNK **);
extern M2C_UNK (*D_006AF7F0)(M2C_UNK **);

void func_005174E8(void *arg0, void *arg1) {
    s32 d;
    s32 c;

    d = M2C_FIELD(arg1, s32 *, 0x24);
    c = M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0) = M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x20) = c;
    M2C_FIELD(arg0, s32 *, 0x24) = d;
}
