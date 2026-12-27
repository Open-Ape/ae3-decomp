#include "common.h"
#include "placeholder.h"

extern s32 mgsMemoryCheck_update;
extern s32 mgsMemoryCheck_delete;
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsMemoryCheck_loadLayout(u8 *);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);

/* Makes the task that checks the memory card before Mesal Gear Solid starts. */
extern "C" u8 *mgsMemoryCheck_create(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x340);
    FIELD(temp_2, s32, 0xB8) = 0;
    mgsTasks_add(arg0, temp_2, 0, &mgsMemoryCheck_update, &mgsMemoryCheck_delete);
    if ((temp_2 != 0) && (mgsMemoryCheck_loadLayout(temp_2) < 0)) {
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
