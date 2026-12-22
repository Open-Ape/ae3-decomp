#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF178)(M2C_UNK **, s32);
extern s32 (*D_006AF240)(M2C_UNK **, s32);

void func_005113E4(void *arg0, void *arg1) {
    u8 b = M2C_FIELD(arg1, u8 *, 0);
    f32 f = M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, u8 *, 0) = b;
    M2C_FIELD(arg0, f32 *, 4) = f;
    M2C_FIELD(arg0, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 1);
    M2C_FIELD(arg0, u8 *, 2) = (u8) M2C_FIELD(arg1, u8 *, 2);
    M2C_FIELD(arg0, u8 *, 3) = (u8) M2C_FIELD(arg1, u8 *, 3);
}
