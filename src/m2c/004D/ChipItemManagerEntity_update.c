#include "common.h"
#include "m2c_macros.h"
void func_002465D0();
void func_0024B820();
void func_0024B828();
void func_002801EC();
int func_0032D214();
M2C_UNK func_004D3E04();
M2C_UNK func_004D3F1C();
void func_004D4184();
s32 func_004D46F8();
M2C_UNK func_004D4B28();
extern s128 D_006DEAD0;
extern M2C_UNK D_006DEAE0;

void ChipItemManagerEntity_update(void *arg0) {
    s16 *temp_t7;
    s32 temp_s1;
    s32 temp_t5;
    s32 temp_t7_2;
    s32 temp_t7_3;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void **temp_v0;
    void *temp_s0;

    var_s1 = 0;
    func_0024B820(&D_006DEAE0, 0x80FFFF00);
    temp_v0 = (void **)func_0032D214();
    if (temp_v0 != NULL) {
        var_s1 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, D_006DEAD0);
    }
    var_s2 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x7C) > 0) {
        do {
            temp_t7 = (s16 *)((var_s2 * 2) + M2C_FIELD(arg0, s32 *, 0x78));
            var_s2 += 1;
            func_004D4B28(M2C_FIELD(arg0, s32 *, 0x74) + (*temp_t7 * 0x180), var_s1);
        } while (var_s2 < M2C_FIELD(arg0, s32 *, 0x7C));
    }
    if (M2C_FIELD(arg0, s32 *, 0x7C) > 0) {
        var_s3 = 0;
        do {
            temp_s1 = var_s3 * 2;
            if (func_004D46F8(M2C_FIELD(arg0, s32 *, 0x74) + (*(s16 *)(temp_s1 + M2C_FIELD(arg0, s32 *, 0x78)) * 0x180)) == 0) {
                temp_s0 = (void *)(M2C_FIELD(arg0, s32 *, 0x74) + (*(s16 *)(temp_s1 + M2C_FIELD(arg0, s32 *, 0x78)) * 0x180));
                temp_t7_2 = M2C_FIELD(temp_s0, s32 *, 0x34);
                if (temp_t7_2 != 0) {
                    func_002801EC(M2C_FIELD(temp_s0, s32 *, 0x24), temp_t7_2);
                }
                M2C_FIELD(temp_s0, s32 *, 0x34) = 0;
                M2C_FIELD(temp_s0, s32 *, 0x88) = 0;
                func_002465D0(temp_s0 + 0x50);
                M2C_FIELD(temp_s0, _Bool *, 0x20) = 0;
                temp_t5 = M2C_FIELD(arg0, s32 *, 0x7C) - 1;
                if (var_s3 < temp_t5) {
                    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x78);
                    *(u16 *)(temp_s1 + temp_t7_3) = *(u16 *)((temp_t5 * 2) + temp_t7_3);
                }
                M2C_FIELD(arg0, s32 *, 0x7C) = temp_t5;
            } else {
                var_s3 += 1;
            }
        } while (var_s3 < M2C_FIELD(arg0, s32 *, 0x7C));
    }
    func_004D3E04(arg0);
    func_004D3F1C(arg0);
    func_004D4184(arg0 + 0xB0);
    func_0024B828(&D_006DEAE0);
}
