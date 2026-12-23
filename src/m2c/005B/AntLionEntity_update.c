#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(void *, f32);

void AntLionEntity_update(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x140) = (s32) (M2C_FIELD(arg0, s32 *, 0x140) + 1);
    Timer_advance(arg0 + 0x144, 1.0f);
}
