#include "common.h"
#include "m2c_macros.h"

s32 strcmp(s32, M2C_UNK *);                  /* extern */
extern M2C_UNK D_006EF6E8;
extern M2C_UNK D_006EF6F0;

void func_005231B8(void *arg0, s32 arg1) {
    if (strcmp(arg1, &D_006EF6E8) == 0) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + 0x40);
    } else if (strcmp(arg1, &D_006EF6F0) == 0) {
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 0x70);
    }
}
