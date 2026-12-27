#include "common.h"
#include "m2c_macros.h"

s32 operator_newArray(s32);
extern M2C_UNK AimList_vtable;

/* Makes an empty list with room for the given number of targets at which a costume or gadget can aim. */
void AimList_construct(void *arg0, s32 arg1) {
    s32 temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &AimList_vtable;
    temp_v0 = operator_newArray(arg1 * 4);
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
