#include "common.h"
#include "placeholder.h"

extern s32 mgsPauseMenu_update;
extern s32 mgsPauseMenu_delete__002CC128 __asm__("mgsPauseMenu_delete");
extern "C" s32 mgsPauseMenu_initialize(void *);
extern "C" s32 memset(void *, s32, s32);
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);

/* Makes the pause menu of Mesal Gear Solid as part of a list of screens; if loading fails it is marked for removal. */
extern "C" u8 *mgsPauseMenu_create(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x1a8);
    memset(temp_2, 0, 0x1a8);
    mgsTasks_add(arg0, temp_2, 0, &mgsPauseMenu_update, &mgsPauseMenu_delete__002CC128);
    if ((temp_2 != 0) && (mgsPauseMenu_initialize(temp_2) < 0)) {
        var_14 = FIELD(temp_2, u8 *, 8);
        FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
        if (var_14 != 0) {
            FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
            var_14 = FIELD(var_14, u8 *, 8);
            goto loop_3;
        }
    }
    return temp_2;
}
