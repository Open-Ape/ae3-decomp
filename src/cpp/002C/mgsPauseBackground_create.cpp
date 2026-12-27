#include "common.h"
#include "placeholder.h"

extern s32 mgsPauseBackground_update;
extern s32 mgsPauseBackground_delete__002CC630 __asm__("mgsPauseBackground_delete");
extern "C" s32 mgsPauseBackground_initialize(void *);
extern "C" s32 memset(void *, s32, s32);
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);

/* Makes the background of the pause menu of Mesal Gear Solid; if loading fails it is marked for removal. */
extern "C" u8 *mgsPauseBackground_create(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x48);
    memset(temp_2, 0, 0x48);
    mgsTasks_add(arg0, temp_2, 0, &mgsPauseBackground_update, &mgsPauseBackground_delete__002CC630);
    if ((temp_2 != 0) && (mgsPauseBackground_initialize(temp_2) < 0)) {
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
