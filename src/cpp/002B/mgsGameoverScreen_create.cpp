#include "common.h"
#include "placeholder.h"

extern s32 mgsGameoverScreen_update;
extern s32 mgsGameoverScreen_delete__002BEF14 __asm__("mgsGameoverScreen_delete");
extern "C" s32 mgsGameoverScreen_initialize(void *);
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 memset(u8 *, s32, s32);

/* Makes the game over screen and adds it to the task list of its scene; the task is stopped if loading fails. */
extern "C" u8 *mgsGameoverScreen_create(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x74);
    memset(temp_2, 0, 0x74);
    mgsTasks_add(arg0, temp_2, 0, &mgsGameoverScreen_update, &mgsGameoverScreen_delete__002BEF14);
    if ((temp_2 != 0) && (mgsGameoverScreen_initialize(temp_2) < 0)) {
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
