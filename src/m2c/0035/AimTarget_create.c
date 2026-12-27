#include "common.h"
#include "m2c_macros.h"

void AimTarget_construct(void *, s32, void *, f32);
void *_Znwj(M2C_UNK);

/* Creates a plain target for a selected entity and stores its search cone and alignment rating. */
void *AimTarget_create(s32 arg0, s32 arg1, void *arg2, void *arg3) {
    void *temp_v0;

    temp_v0 = _Znwj(0x70);
    AimTarget_construct(temp_v0, arg1, arg2, M2C_FIELD(arg3, f32 *, 0x20));
    return temp_v0;
}
