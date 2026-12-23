#include "common.h"
#include "m2c_macros.h"

void func_00237D5C();
void func_0024B820();
void func_0024B828();
void func_004D41C8();
void func_004D4224();
void func_004D4298();
extern M2C_UNK D_006DEAB8;

void ChipItemManagerEntity_preDraw(void *arg0) {
    s16 temp_a2;
    s32 temp_t7;
    s32 var_s2;
    void *temp_s0;

    func_0024B820(&D_006DEAB8, 0x80FFFF00);
    var_s2 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x7C) > 0) {
        do {
            temp_t7 = var_s2 * 2;
            var_s2 += 1;
            temp_a2 = *(s16 *)(temp_t7 + M2C_FIELD(arg0, s32 *, 0x78));
            temp_s0 = (void *)(M2C_FIELD(arg0, s32 *, 0x74) + (temp_a2 * 0x180));
            if (M2C_FIELD(temp_s0, s32 *, 0x38) != 0) {
                func_004D4224(temp_s0, arg0, temp_a2);
            }
            func_004D4298(temp_s0);
        } while (var_s2 < M2C_FIELD(arg0, s32 *, 0x7C));
    }
    func_004D41C8(arg0 + 0xB0);
    func_00237D5C(arg0 + 0x80);
    func_0024B828(&D_006DEAB8);
}
