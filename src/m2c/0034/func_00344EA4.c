#include "common.h"
#include "m2c_macros.h"
void func_00344F3C(M2C_UNK **);
void func_00344FA0(void **);
extern f32 D_00635484;
extern s32 D_00697CF0;

void func_00344EA4(void *owner, f32 duration) {
    s8 *base = owner;
    void *state;

    state = M2C_FIELD(M2C_FIELD(base, void **, 0x2E4), void **, 4);
    if (duration <= 0.0f) {
        M2C_FIELD(owner, s32 *, 0x830) = 0;
        func_00344FA0(owner);
        M2C_FIELD(state, s32 *, 0xC) = (s32) D_00697CF0;
        return;
    }
    M2C_FIELD(state, s32 *, 0xC) = 0;
    base = state;
    M2C_FIELD(owner, s32 *, 0x830) = (s32) ((s32) (duration * D_00635484) + 1);
    M2C_FIELD(base, f32 *, 0x18) = 4.0f;
    M2C_FIELD(state, f32 *, 0x1C) = 2.0f;
    M2C_FIELD(state, f32 *, 0x14) = duration;
    func_00344F3C(owner);
}
