#include "common.h"
#include "m2c_macros.h"
s32 genieEntity_create();
s32 func_0032B9B4();
void *func_00592430();
void func_00592BE8();
extern s32 D_00697174;

void *func_005923BC(void *arg0) {
    s32 temp_t7;
    void *temp_a0;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40) - 1;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_t7;
    if (temp_t7 == 0) {
        genieEntity_create(M2C_FIELD(arg0, void **, 0x38), 0);
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x38);
    (*M2C_FIELD(temp_a0, void (***)(void *), 0x40))(temp_a0 + 0x40);
    func_00592BE8(M2C_FIELD(arg0, void **, 0x38));
    if (D_00697174 != 0) {
        func_0032B9B4(D_00697174);
    }
    return func_00592430(arg0);
}
