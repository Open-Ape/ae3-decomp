#include "common.h"
#include "placeholder.h"

extern s32 mgsHintScreen_update;
extern s32 mgsHintScreen_delete;
extern u8 *D_00693A18;
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsHintScreen_initialize(u8 *, s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 memset(u8 *, s32, s32);

/* Makes the hint screen and adds it to a task list; the screen stays closed until it is opened. */
extern "C" u8 *mgsHintScreen_create(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x1B0);
    memset(temp_2, 0, 0x1B0);
    mgsTasks_add(arg0, temp_2, 0, &mgsHintScreen_update, &mgsHintScreen_delete);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0x180) = arg0;
        FIELD(temp_2, s32, 0x1AC) = arg2;
        if (mgsHintScreen_initialize(temp_2, arg1) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
        D_00693A18 = temp_2;
    }
    return temp_2;
}
