/* matching device: -Os -G0 matches the existing folder settings for state dispatch. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8();
void func_00104470();
f32 func_0010B0D4();
void func_0010B1F0();
void func_0010CD64(void *, f32);

void func_0045E2F4(void *self)
{
    f32 endFrame;
    f32 threshold;
    f32 rangeStart;
    f32 startTime;
    s32 state;
    void *target;
    void *nextTarget;

    startTime = func_0010B0D4(0, 3) * 0.03333333f;
    threshold = func_0010B0D4(0, 4) * 0.03333333f;
    state = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    /* matching device: keep both no-op cases to preserve the signed state dispatch. */
    if (state != 1) {
        if (state >= 2) {
        } else if (state != 0) {
        } else {
            if ((M2C_FIELD(self, s32 *, 0x58) - 1) != M2C_FIELD(self, s32 *, 0x5C)) {
                target = M2C_FIELD(self, void **, 0x134);
                M2C_FIELD(M2C_FIELD(target, void **, 0x124), f32 *, 0x24) = startTime;
                M2C_FIELD(target, f32 *, 0x150) = 3.4028235e38f;
                M2C_FIELD(target, f32 *, 0x154) = 3.4028235e38f;
            }
            func_00104470(self, 1);
            func_0010CD64(self + 0xDF0, 18.0f);
            func_0010CD64(self + 0xF70, 26.0f);
        }
    } else {
        if ((threshold - 5.0f) <= M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            func_0010B1F0(1);
        }
        if (!(threshold <= M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x134), void **, 0x124), f32 *, 0x24))) {
            return;
        }
        rangeStart = func_0010B0D4(0, 4) * 0.03333333f;
        endFrame = func_0010B0D4(0, 5);
        nextTarget = M2C_FIELD(self, void **, 0x134);
        M2C_FIELD(nextTarget, f32 *, 0x150) = rangeStart;
        M2C_FIELD(nextTarget, f32 *, 0x154) = (f32) ((endFrame - 1.0f) * 0.03333333f);
        func_001043E8(self, 6, 1);
    }
}
