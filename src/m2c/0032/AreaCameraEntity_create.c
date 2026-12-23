#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);
M2C_UNK AreaCameraEntity_construct(M2C_UNK **);
M2C_UNK **func_0041B800(M2C_UNK);

M2C_UNK **AreaCameraEntity_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x70);
    AreaCameraEntity_construct(temp_v0);
    return temp_v0;
}
