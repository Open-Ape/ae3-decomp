#include "common.h"

struct Name;
extern s8 D_00696CA4;
extern s8 D_00696CD4;
extern s32 D_00696D00;

void func_00316F3C(void) {
    s32 temp_t6;

    temp_t6 = D_00696D00 - 1;
    if (D_00696D00 != 0) {
        D_00696D00 = temp_t6;
        if (temp_t6 == 0) {
            D_00696CA4 = 0;
            D_00696CD4 = 0;
        }
    }
}
