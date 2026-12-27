#include "common.h"
#include "placeholder.h"

extern s32 mgsSaveScreen_update;
extern s32 mgsSaveScreen_delete;
extern u8 *D_00693CCC;
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 mgsSaveScreen_initialize(u8 *, s32);

/* Makes the save screen of the mini game as a task that waits until it is opened; the second argument stands for
 * title, game or ending. */
extern "C" u8 *mgsSaveScreen_create(s32 arg0, s32 arg1) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x8C0);
#ifdef VERSION_SCPS_15096
    FIELD(temp_2, s32, 0x624) = 0;
#else
    FIELD(temp_2, s32, 0x628) = 0;
#endif
    mgsTasks_add(arg0, temp_2, 0, &mgsSaveScreen_update, &mgsSaveScreen_delete);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0x544) = arg0;
        if (mgsSaveScreen_initialize(temp_2, arg1) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
        D_00693CCC = temp_2;
    }
    return temp_2;
}
