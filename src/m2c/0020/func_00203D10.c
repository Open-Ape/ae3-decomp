#include "common.h"

typedef struct {
    s32 mode, phase;
    u8 pad[0x30];
    s32 handle38, unused, handle40;
} State;
extern u8 D_006354FB;
extern State *D_006477E8;
void func_00362CD4(s32);
void func_00362D64(s32);

void func_00203D10(void)
{
    if (D_006354FB)
        return;
    if (D_006477E8->phase == 6) {
        if (D_006477E8->mode != 1)
            func_00362CD4(D_006477E8->handle40);
        if (D_006477E8->mode == 0)
            func_00362D64(D_006477E8->handle38);
        D_006477E8->phase = 7;
    }
}
