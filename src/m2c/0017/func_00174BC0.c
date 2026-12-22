#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
M2C_UNK func_0017D2D8();                         /* extern */
M2C_UNK func_00199790();                         /* extern */
M2C_UNK func_00199C90();                         /* extern */
M2C_UNK func_00199F7C();                         /* extern */
M2C_UNK func_0019A17C();                         /* extern */
M2C_UNK func_001A6F0C();                         /* extern */
M2C_UNK func_002764C8();                         /* extern */
extern void **(***D_0063D564)(M2C_UNK);

void func_00174BC0(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_s1;
    s32 var_s1_2;
    void *temp_a0_3;

    var_s1 = 0;
    func_0017D2D8(M2C_FIELD(arg0, void **, 8) + 0x610);
    do {
        temp_a0 = M2C_FIELD(arg0, void **, 8) + (var_s1 * 0x1C);
        var_s1 += 1;
        func_00199790(temp_a0 + 0x6E0);
    } while (var_s1 < 2);
    var_s1_2 = 0;
    func_00199C90(M2C_FIELD(arg0, void **, 8) + 0x720);
    func_00199F7C(M2C_FIELD(arg0, void **, 8) + 0x780);
    do {
        temp_a0_2 = M2C_FIELD(arg0, void **, 8) + (var_s1_2 * 0x60);
        var_s1_2 += 1;
        func_001A6F0C(temp_a0_2 + 0x790);
    } while (var_s1_2 < 3);
    func_0019A17C(M2C_FIELD(arg0, void **, 8) + 0x8B0);
    temp_a0_3 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_a0_3, s32 *, 0x8CC) == 0) {
        func_002764C8(M2C_FIELD(temp_a0_3, s32 *, 0x14));
    }
}
