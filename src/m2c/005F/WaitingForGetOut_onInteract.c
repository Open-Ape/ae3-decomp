#include "common.h"
#include "m2c_macros.h"
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94();

void WaitingForGetOut_onInteract(void *arg0) {
    u8 sp[0x10];
    u8 temp_t6;

    s32 handle = M2C_FIELD(arg0, s32 *, 0x14);
    func_0028552C(sp, M2C_FIELD(arg0, s128 *, 0x60), 200.0f, (void *)handle, 1);
    temp_t6 = M2C_FIELD(arg0, u8 *, 0x80);
    if (temp_t6 == 0) {
        if ((*(s32 *)(sp + 4)) > 0) {
            M2C_FIELD(arg0, u8 *, 0x80) = 1U;
        } else {
            M2C_FIELD(arg0, u8 *, 0x80) = 0U;
        }
    } else if ((temp_t6 == 1) && ((*(s32 *)(sp + 4)) == 0)) {
        M2C_FIELD(arg0, u8 *, 0x80) = 0U;
    }
    func_0044BE94(sp);
}
