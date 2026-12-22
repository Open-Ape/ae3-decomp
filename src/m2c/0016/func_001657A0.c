#include "common.h"
#include "m2c_macros.h"

extern void **D_0063D564;
extern s32 D_0063D5A8;

void func_001657A0(void) {
    if (D_0063D5A8 != 0) {
        M2C_FIELD(*D_0063D564, void (**)(void **, s32), 0xC)(D_0063D564, D_0063D5A8);
        D_0063D5A8 = 0;
    }
}
