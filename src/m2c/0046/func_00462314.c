#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();
M2C_UNK func_0046328C();
M2C_UNK func_004632AC();
M2C_UNK func_00463258();
M2C_UNK func_0046327C();
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A44F0;

void func_00462314(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 first = M2C_FIELD(arg0, s32 *, 0x20);
    s32 last = M2C_FIELD(arg0, s32 *, 0x24);

    M2C_FIELD(arg0, void **, 0) = &D_006A44F0;
    func_0046327C(first, last, 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x20);
    func_004632AC(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, 0x28) - temp_t7) >> 4);
    func_00463258(M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x14);
    func_0046328C(temp_t7_2, (s32) (M2C_FIELD(arg0, s32 *, 0x1C) - temp_t7_2) >> 5);
    M2C_FIELD(arg0, void **, 0) = &D_006A31D0;
    func_0041A3B0(arg0);
}
