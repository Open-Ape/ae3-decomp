#include "common.h"
#include "m2c_macros.h"

f32 func_00202A5C(f32, f32, f32);
void func_00362DA4(void *, f32);
void func_00362E94(s32, u8);
s32 func_0036900C(void **);
s32 func_004D138C(void *);
extern f32 D_00635488;
extern void *D_006477E8;
extern void **D_006981D0;

void func_00202CD4(void)
{
    void *state;
    f32 volume;
    f32 scaled;
    s32 mode = M2C_FIELD(D_006477E8, s32 *, 4);

    if (mode == 8) {
        if (func_0036900C(D_006981D0)) {
            func_00362E94(M2C_FIELD(D_006477E8, s32 *, 0x30), 0);
            M2C_FIELD(D_006477E8, s32 *, 4) = 1;
            return;
        }
        func_00362E94(M2C_FIELD(D_006477E8, s32 *, 0x30), 1);
        return;
    }
    if (mode == 6) {
        M2C_FIELD(D_006477E8, f32 *, 0x44) += D_00635488;
    } else {
        M2C_FIELD(D_006477E8, f32 *, 0x44) = 0.0f;
    }
    func_004D138C(D_006477E8);
    state = D_006477E8;
    volume = func_00202A5C(M2C_FIELD(state, f32 *, 0x4C),
                          M2C_FIELD(state, f32 *, 0x50), M2C_FIELD(state, f32 *, 0x54));
    M2C_FIELD(state, f32 *, 0x4C) = volume;
    /* matching device: keep the scale load in f20 and multiply with f0 first. */
    scaled = M2C_FIELD(state, f32 *, 0x5C);
    scaled = volume * M2C_FIELD(state, f32 *, 0x5C);
    func_00362DA4(M2C_FIELD(state, void **, 0x30), scaled);
    func_00362DA4(M2C_FIELD(state, void **, 0x38), scaled);
    func_00362DA4(M2C_FIELD(state, void **, 0x40), scaled);
}
