#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Entity_vtable;
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

void BulletEntity_006A4030_destruct(M2C_UNK **arg0) {
    *arg0 = &Entity_vtable;
}
