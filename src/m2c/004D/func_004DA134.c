#include "common.h"
#include "m2c_macros.h"

s32 strcmp(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_004DA294(void *);                      /* extern */
extern M2C_UNK D_006DFC20;
extern M2C_UNK D_006DFC30;

void func_004DA134(void *arg0, s32 arg1) {
    if (strcmp(arg1, &D_006DFC30) == 0) {
        func_004DA294(arg0);
        return;
    }
    if (strcmp(arg1, &D_006DFC20) == 0) {
        M2C_FIELD(arg0, s32 *, 0x414) = (s32) (M2C_FIELD(arg0, s32 *, 0x414) + 1);
    }
}
