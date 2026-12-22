#include "common.h"

void func_001097E8();                     /* static */
extern u8 D_006354E0;
extern u8 D_006354EA;

void func_00109764(s32 *arg0) {
    s32 i;
    s32 ok;

    ok = 0;
    if (D_006354EA != 0) {
        ok = D_006354E0 == 0;
    }
    if ((u8)ok) {
        for (i = 0; i < *arg0; i++) {
            func_001097E8((u8 *)arg0 + i * 0x90 + 0x10);
        }
    }
}
