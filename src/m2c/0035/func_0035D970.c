#include "common.h"

typedef struct {
    s32 held;
    s32 pressed;
} Pad;

extern u8 D_00742C60;
extern Pad D_006496F8;
extern s32 D_00697D50;
extern char D_00713E00[];

s32 func_0035E404(char *);
void func_0035E4AC(s32);
void func_0035E5FC(s32, s32);
s32 func_0035E4E4(s32, s32);
void func_0035E5CC(s32);
void func_0035E474(s32);

void func_0035D970(void)
{
    Pad *pad;

    if (!D_00742C60)
        return;
    pad = &D_006496F8;
    if (pad->pressed & 0x800) {
        if (D_00697D50 < 0) {
            D_00697D50 = func_0035E404(D_00713E00);
            if (D_00697D50 >= 0) {
                func_0035E4AC(D_00697D50);
                func_0035E5FC(D_00697D50, 1);
            }
        }
    } else if (pad->pressed & 0x4000) {
        if (D_00697D50 >= 0)
            func_0035E474(D_00697D50);
        D_00697D50 = -1;
    }
    if (D_00697D50 < 0)
        return;
    if (func_0035E4E4(D_00697D50, 0)) {
        if (pad->pressed & 0x400)
            func_0035E5CC(D_00697D50);
    } else {
        if (pad->pressed & 0x2000)
            func_0035E4AC(D_00697D50);
    }
}
