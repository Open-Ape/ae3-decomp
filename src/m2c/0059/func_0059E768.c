#include "common.h"
#include "m2c_macros.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

void func_00332428();
void func_00345520(void *, f32);
extern const f32 D_00635484;

void func_0059E768(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if ((u32) (M2C_FIELD(M2C_FIELD(temp_s0, void **, 0x40C), s32 *, 0x18) - 0x10) < 2U) {
        M2C_FIELD(temp_s0, s32 *, 0x244) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x240) = 0;
        M2C_FIELD(temp_s0, f32 *, 0x24C) = -40.0f;
        M2C_FIELD(arg0, s32 *, 0x1D4) = 0x270F;
        M2C_FIELD(temp_s0, f32 *, 0x254) = -40.0f;
        M2C_FIELD(temp_s0, f32 *, 0x250) = -40.0f;
        M2C_FIELD(arg0, f32 *, 0x1F8) = 10.0f;
    } else {
        func_00345520(temp_s0, 0.4f);
        if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
            M2C_FIELD(temp_s0, f32 *, 0x24C) = 78.0f;
            M2C_FIELD(temp_s0, s32 *, 0x84C) = 2;
            M2C_FIELD(temp_s0, f32 *, 0x254) = 78.0f;
            M2C_FIELD(temp_s0, f32 *, 0x250) = 78.0f;
            M2C_FIELD(temp_s0, s32 *, 0x244) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x240) = 0;
        } else {
            func_00345520(temp_s0, -156.0f);
        }
        M2C_FIELD(arg0, f32 *, 0x1F8) = 99999.0f;
        M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) (D_00635484 * 0.9f);
    }
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 0;
    func_00332428(temp_s0 + 0x2E8, 0xA);
    M2C_FIELD(arg0, f32 *, 0x1FC) = (f32) (s32) (randomRange(0.15f, 0.4f) * D_00635484);
}
