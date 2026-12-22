#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
s32 *func_0044E280();                            /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
void func_0051A1F0(); /* static */
M2C_UNK (***func_0051BEFC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BF70(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BFE0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C050(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C0B8(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C144(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C4FC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
M2C_UNK (***func_0051C684(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);
extern M2C_UNK (*D_006A4470)(M2C_UNK **);
extern M2C_UNK (*D_006A4508)(M2C_UNK **);
extern M2C_UNK (*D_006A4B48)(M2C_UNK **);
extern M2C_UNK (*D_006AF7B8)(M2C_UNK **);
extern M2C_UNK (*D_006AF7F0)(M2C_UNK **);

s32 *func_00101584();
s32 *func_0044E280();
void func_0051A1F0();

static inline s32 *alloc_00101584(s32 n) {
    s32 *p = func_00101584(n);
    if (p == NULL) p = func_0044E280(n);
    return p;
}

s32 func_0051A0FC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p;

    if (arg1 != 0) {
        p = alloc_00101584(arg1 * 16);
    } else {
        p = 0;
    }
    func_0051A1F0(arg2, arg3, p, 0);
    return (s32) p;
}
