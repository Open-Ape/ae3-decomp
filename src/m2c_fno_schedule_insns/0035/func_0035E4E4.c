/* matching device: -Os -G0 -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

extern s32 *D_00742CB4;
extern s32 *func_0035E744(s32);
extern s32 func_0035E200(s8 *);

s32 func_0035E4E4(s32 index, u8 strict)
{
    s32 result;
    if ((u32)index >= 2) {
        result = 0;
    } else {
        s32 *slot = func_0035E744(index);
        if (strict) {
            result = 0;
            if (slot == D_00742CB4 && slot[0] == 9)
                result = func_0035E200((s8 *)slot) != 0;
        } else {
            result = slot == D_00742CB4;
        }
    }
    return result;
}
