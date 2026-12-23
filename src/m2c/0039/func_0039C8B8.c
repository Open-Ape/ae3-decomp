#include "common.h"
#include "m2c_macros.h"

void *EntityHandle_assign(void *, void *);
void func_00441F40(void *);
extern s128 D_0071F160;

void func_0039C8B8(void *arg0, void **arg1) {
    u8 sp[64];
    func_00441F40(sp);
    if (M2C_FIELD(*arg1, s32 (**)(void **, s128, void *), 0xC)(arg1, D_0071F160, sp) & 0xFF) {
        EntityHandle_assign(M2C_FIELD(arg0, void **, 4) + 0x9A0, arg1);
    }
}
