#include "common.h"
#include "m2c_macros.h"

char *strcpy(char *, const char *);               /* extern */
extern char D_00635550[];
extern const char D_006CD2F0[];

void func_0015BF7C(void **arg0) {
    if (M2C_FIELD(*arg0, s32 *, 8) == 1) {
        strcpy(D_00635550, D_006CD2F0);
        strcpy(D_00635550 + 0x4000, D_006CD2F0);
    }
}
