#include "common.h"

typedef struct { s32 *begin; s32 *end; } Vec_006981B8;
extern Vec_006981B8 D_006981B8;

void func_00368A68(void) {
    u32 i;

    i = 0;
    goto check;
body:
    i++;
check:
    if (i < (u32) (D_006981B8.end - D_006981B8.begin)) {
        goto body;
    }
}
