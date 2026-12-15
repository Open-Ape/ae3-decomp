#include "common.h"

extern s32 D_00698204;
extern u8 D_00698200;
extern u32 D_00698208;
extern char D_007153E0[];
u32 func_0035E404(const char *);
s32 func_0035E4AC(u32);
s32 func_0035E5FC(u32, s32);
s32 func_0035E474(u32);

void func_0036B8F0(void)
{
    if (D_00698204 == 0) {
        if (D_00698200) {
            D_00698204 = 1;
            D_00698208 = func_0035E404(D_007153E0);
            func_0035E4AC(D_00698208);
            func_0035E5FC(D_00698208, 1);
        }
    } else if (D_00698204 == 1) {
        if (!D_00698200) {
            func_0035E474(D_00698208);
            D_00698204 = 0;
        }
    }
}
