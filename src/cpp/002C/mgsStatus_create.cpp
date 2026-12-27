#include "common.h"
#include "placeholder.h"

extern u8 *D_00693A1C;
extern "C" u8 *_Znwj(s32);
extern s32 mgsStatus_update;
extern s32 mgsStatus_delete;
extern "C" s32 mgsStatus_loadLayouts(u8 *);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 memset(u8 *, s32, s32);

/* Makes the status display as a task of the player; it keeps pointers to health, chosen weapon and ammunition and
 * reads them in every frame. */
extern "C" u8 *mgsStatus_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x2C0);
    memset(temp_2, 0, 0x2C0);
    mgsTasks_add(arg0, temp_2, 0, &mgsStatus_update, &mgsStatus_delete);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0x29C) = arg0;
        FIELD(temp_2, s32, 0x2BC) = arg3;
        FIELD(temp_2, s32, 0x2B4) = arg1;
        FIELD(temp_2, s32, 0x2B8) = arg2;
        if (mgsStatus_loadLayouts(temp_2) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
        D_00693A1C = temp_2;
    }
    return temp_2;
}
