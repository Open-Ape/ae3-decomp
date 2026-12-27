#include "common.h"

s32 D_0072C5A8;
extern s32 D_00727AA0[];
s32 l_stop(void *arg0);

void Sg2Mem_checkInit(void) {
    if (D_0072C5A8 == 0) {
        l_stop(D_00727AA0);
    }
}
