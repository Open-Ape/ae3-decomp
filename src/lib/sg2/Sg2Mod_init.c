#include "common.h"

s32 sh_getNullHandle(void);
s32 Sg2Callbacks_setAt(s32, void (*)(void));
void Sg2Mod_update(void);
extern s32 D_00746FB0[48];
s32 D_0072C614;
s32 D_0072C61C;
s32 D_0072C620;

s32 Sg2Mod_init(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 48; i++) {
        D_00746FB0[i] = 0;
    }
    v = sh_getNullHandle();
    D_0072C61C = v;
    D_0072C620 = 1;
    D_0072C614 = v;
    Sg2Callbacks_setAt(2, Sg2Mod_update);
    return 0;
}
