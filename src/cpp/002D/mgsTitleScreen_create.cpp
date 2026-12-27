#include "common.h"
#include "placeholder.h"

extern s32 mgsTitleScreen_update;
extern s32 mgsTitleScreen_delete;
extern "C" u8 *_Znwj(s32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 mgsTitleScreen_initialize(u8 *);
extern "C" s32 mgsTitleScreen_construct(u8 *);

/* Makes the title picture of Mesal Gear Solid with the dancing monkeys as a task of a list. */
extern "C" u8 *mgsTitleScreen_create(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x150);
    mgsTitleScreen_construct(temp_2);
    mgsTasks_add(arg0, temp_2, 0, &mgsTitleScreen_update, &mgsTitleScreen_delete);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0xEC) = arg0;
        if (mgsTitleScreen_initialize(temp_2) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
    }
    return temp_2;
}
