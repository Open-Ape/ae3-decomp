#include "common.h"

extern s32 D_006496F8;
extern u8 D_006981F9;

void func_0036B7EC(void)
{
    f32 t;

    if (D_006496F8 & 4)
        D_006981F9 = 1;
    if (D_006981F9) {
        for (t = 0.0f; t < 3000000.0f; t += 1.0f)
            ;
    }
}
