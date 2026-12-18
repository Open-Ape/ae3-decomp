/* matching device: -fno-schedule-insns for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

int func_0018B5E8(void *, int);
s32 *func_002716BC(void);
void func_00371424(s32 *, s32, s32);
extern M2C_UNK D_006AC8F8;
extern s8 D_00735138;
extern M2C_UNK *D_00735140;

s32 func_001B0FC0(void *arg0)
{
    s32 var_t3;
    void *temp_s1;
    void *temp_s2;
    void *temp_t4;
    void *temp_t5;
    void *temp_t7;

    void *first = arg0 + 0x464;
    temp_s2 = arg0 + 0x654;
    temp_s1 = arg0 + 0x5F8;
    if (D_00735138 == 0) {
        D_00735138 = 1;
        D_00735140 = &D_006AC8F8;
    }
    M2C_FIELD(arg0, s32 *, 0x6EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x458) = 0;
    func_0018B5E8(first, 1);
    M2C_FIELD(arg0, M2C_UNK ***, 0x650) = NULL;
    func_0018B5E8(temp_s2, 1);
    M2C_FIELD(arg0, s32 *, 0x5EC) = 0;
    func_0018B5E8(temp_s1, 1);
    M2C_FIELD(arg0, s32 *, 0x5A8) = 0;
    func_0018B5E8(arg0 + 0x5AC, 1);
    s32 limit = 2;
    temp_t4 = M2C_FIELD(arg0, void **, 0x70);
    temp_t5 = arg0 + 0x5B8;
    var_t3 = 0;
    if (M2C_FIELD(temp_t4, s32 *, 0x3C) > limit) {
        var_t3 = M2C_FIELD(M2C_FIELD(temp_t4, void **, 0x38), s32 *, 8);
    }
    M2C_FIELD(temp_t5, s32 *, 0x20) = var_t3;
    M2C_FIELD(temp_t5, s8 *, 0x2A) = 1;
    M2C_FIELD(temp_t5, s32 *, 0x24) = 0;
    M2C_FIELD(temp_t5, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x5EC) = 0;
    func_0018B5E8(temp_s1, 3);
    M2C_FIELD(arg0, f32 *, 0x63C) = 0.1f;
    M2C_FIELD(arg0, s32 *, 0x644) = 0xA;
    M2C_FIELD(arg0, f32 *, 0x640) = 0.1f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x650) = &D_00735140;
    func_0018B5E8(temp_s2, 3);
    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    M2C_FIELD(temp_t7, s8 *, 0xA2) = 0;
    M2C_FIELD(temp_t7, s32 *, 0xA4) = 0;
    func_00371424(func_002716BC(), (s32)(arg0 + 0x1950), 1);
    return 0;
}
