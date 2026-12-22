#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF178)(M2C_UNK **, s32);
extern s32 (*D_006AF240)(M2C_UNK **, s32);

void func_00511410(void *arg0, void *arg1) {
    f32 a;
    f32 b;
    M2C_FIELD(arg0, s128 *, 0x10) = M2C_FIELD(arg1, s128 *, 0x10);
    a = M2C_FIELD(arg1, f32 *, 0);
    b = M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, s128 *, 0x20) = M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0) = a;
    M2C_FIELD(arg0, f32 *, 4) = b;
    M2C_FIELD(arg0, s128 *, 0x30) = M2C_FIELD(arg1, s128 *, 0x30);
}
