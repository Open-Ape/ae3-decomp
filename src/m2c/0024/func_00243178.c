#include "common.h"
#include "m2c_macros.h"

s32 func_003C2A68(); /* extern */
extern s128 *(*D_006AF100)(void *, s128 *);
extern s128 *(*D_006AF178)(void *, s128 *);

s32 func_00243178(void *object, s128 *point) {
    s128 vectors[4];
    s128 value = *point;
    vectors[0] = M2C_FIELD(object, s128 *, 0x20);
    vectors[1] = M2C_FIELD(object, s128 *, 0x30);
    vectors[2] = value;
    vectors[3] = value;
    return func_003C2A68(&vectors[0], &vectors[1], &vectors[2], &vectors[3]) != 0;
}
