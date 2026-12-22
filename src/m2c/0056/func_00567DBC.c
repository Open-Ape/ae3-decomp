#include "common.h"
#include "m2c_macros.h"

s32 (***func_00221644())(M2C_UNK);                  /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
s32 (***func_0030C21C(void *, M2C_UNK, M2C_UNK))(M2C_UNK); /* extern */
s32 (***func_0030CACC(void *, s32, s32, M2C_UNK))(M2C_UNK); /* extern */
s32 (***func_00316174(s32 (***)(M2C_UNK), M2C_UNK *, s32, s32, s32, s32))(M2C_UNK); /* extern */
s32 (***func_0041B800(M2C_UNK))(M2C_UNK);           /* extern */
extern s32 (*D_006B10E0)(M2C_UNK **);
extern s32 (*D_006B11E0)(M2C_UNK **);

typedef struct { s128 m[4]; } Mat;
void func_00567DBC(void *arg0, s32 arg1, Mat *arg2) {
    s128 t = arg2->m[0];
    M2C_FIELD(arg0, s8 *, 0x50) = 1;
    M2C_FIELD(arg0, s128 *, 0x10) = t;
    M2C_FIELD(arg0, s128 *, 0x20) = arg2->m[1];
    M2C_FIELD(arg0, s128 *, 0x30) = arg2->m[2];
    M2C_FIELD(arg0, s128 *, 0x40) = arg2->m[3];
}
