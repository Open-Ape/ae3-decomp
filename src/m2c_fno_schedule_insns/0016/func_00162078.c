#include "common.h"

extern s32 func_0016070C(u8 *, void *, s32 *);
extern s32 func_00166380(s32 *, void *, s32 *);
extern f32 func_0049C590(void);

s32 func_00162078(u8 *self, void *arg, s32 *data)
{
    /* matching device: keep the first status mask in t7 with -fno-schedule-insns. */
    register s32 bits asm("t7") = func_0016070C(self, arg, data) & 0x8000;
    s32 result = 0;
    if (bits) {
        /* matching device: reuse t7 for the status copied to the return register. */
        register s32 status asm("t7") = func_00166380((s32 *)(self + 0x50), arg, data) ? 0 : 0x8000;
        result = status;
        if (status)
            goto done;
        if (data[9] < 104) {
            if (*(f32 (**)(void))(self + 0x278) != func_0049C590)
                self[0x27E] = 1;
            if (*(f32 (**)(void))(self + 0x290) != func_0049C590)
                self[0x296] = 1;
            if (*(f32 (**)(void))(self + 0x2A8) != func_0049C590)
                self[0x2AE] = 1;
        }
    }
done:
    return result;
}
