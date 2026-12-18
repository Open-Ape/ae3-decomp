#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
void func_0010D040(s32);
void func_0020AF68(void *);

void func_00461D88(void *arg0) {
    f32 remaining;
    s32 state;

    state = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    /* matching device: keep the upper bound in the state dispatch. */
    case 2: break;
    case 0:
        if (M2C_FIELD(arg0, f32 *, 0x124) <= 100.0f) {
            func_0010D040((s32)arg0 + 0x140);
            func_0010D040((s32)arg0 + 0x220);
            func_0010D040((s32)arg0 + 0x300);
        } else {
            remaining = M2C_FIELD(arg0, f32 *, 0x128) - M2C_FIELD(arg0, f32 *, 0x120);
            M2C_FIELD(arg0, f32 *, 0x128) = remaining;
            if (!(remaining <= 0.0f)) break;
        }
        func_0020AF68(arg0);
        break;
    case 1:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
        break;
    }
}
