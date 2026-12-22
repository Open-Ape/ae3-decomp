#include "common.h"
#include "m2c_macros.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

void func_00332428();
void func_0033CBF0();
void func_00343848();
void * func_00344D90();
void * func_00344DA0();
s32 func_00351218();
s32 func_00351498();
typedef struct { s32 first, second; } State;
extern const State D_0070FF40;
extern M2C_UNK D_0070FF48;

void func_005A547C(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x40;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0xE;
    func_00332428(temp_s0 + 0x2E8, 0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0x100);
    M2C_FIELD(temp_s0, _Bool *, 0x850) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 3;
    M2C_FIELD(temp_s0, f32 *, 0x8C0) = 1.0f;
    M2C_FIELD(temp_s0, f32 *, 0x100) = temp_f1;
    M2C_FIELD(temp_s0, f32 *, 0x108) = temp_f1;
    M2C_FIELD(temp_s0, f32 *, 0x104) = temp_f1;
    M2C_FIELD(temp_s0, s32 *, 0xF4) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xF0) = 0;
    func_00343848(temp_s0);
    if (func_00351498(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s0), void **, 8), s32 *, 0x140), 9, &D_0070FF48) == 0) {
        func_00344DA0(temp_s0);
        func_0033CBF0(temp_s0, M2C_FIELD(arg0, s32 *, 0x34));
    }
    f32 offset = randomRange(9.0f, 13.0f);
    temp_f1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), f32 *, 0x46C) + offset;
    M2C_FIELD(arg0, State *, 0x2C) = D_0070FF40;
    M2C_FIELD(arg0, f32 *, 0x38) = temp_f1_2;
    func_00351218(arg0);
}
