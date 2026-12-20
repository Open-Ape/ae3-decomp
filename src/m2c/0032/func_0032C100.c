#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;
/* Inferred mode enum from the shared name for values 2 and 3. */
extern enum Mode { MODE_2 = 2, MODE_3 } D_006499C0;
extern u8 D_0070C8E8[], D_0070C8F0[];

void func_0032A458(void *, u8 *, s32, s32, f32);
void func_00168AD8(f32, f32);
void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);

void func_0032C100(void *self)
{
    M2C_FIELD(self, s32 *, 0x3AC) = 5;
    M2C_FIELD(self, s32 *, 0x3C0) = (s32)(D_00635484 * 60.499996f * 0.016666666f);
    M2C_FIELD(self, s32 *, 0x3C4) = (s32)(D_00635484 * 18.499998f * 0.016666666f);
    M2C_FIELD(self, f32 *, 0x5C) = 10.0f;

    u32 mode = D_006499C0;
    u8 *name = (mode == MODE_2 || mode == MODE_3) ? D_0070C8E8 : D_0070C8F0;
    func_0032A458(self, name, 6, 1, 1.0f);
    func_00168AD8(1.0f, 0.4f);
    func_00168838(0.5f, 0.4f);
    func_00168968(0.2f, 2.0f, -3.0f);
}
