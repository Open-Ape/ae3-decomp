#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
void func_0032593C(void *, u128, void *);
extern s32 D_00697168;
extern void *D_00697CF4;
extern s32 D_006B25D8;
extern u128 D_0070C610;
extern s32 D_0070C620;

void *func_0032A00C(void *owner) {

    void *state = _Znwj(0x170);
    func_0032593C(state, D_0070C610, M2C_FIELD(owner, void **, 4));

    /* matching device: store the owner as a 32-bit EE address before the pointer writes. */
    M2C_FIELD(state, s32 *, 0x168) = (s32)owner;
    M2C_FIELD(state, s32 *, 0x16C) = 0;
    M2C_FIELD(state, f32 *, 0x124) = 3.0f;
    M2C_FIELD(state, f32 *, 0x14C) = (f32) M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x4C);
    s32 fieldValue = (s32) (D_00697168 + 0xB4);
    M2C_FIELD(state, s32 **, 0) = &D_006B25D8;
    M2C_FIELD(state, f32 *, 0x144) = 22.0f;
    M2C_FIELD(state, s32 *, 0x154) = 3;
    M2C_FIELD(state, f32 *, 0x148) = 34.0f;
    M2C_FIELD(state, s32 **, 0x158) = &D_0070C620;
    M2C_FIELD(state, s32 *, 0x150) = fieldValue;
    M2C_FIELD(state, s32 *, 0x15C) = 1;
    return state;
}
