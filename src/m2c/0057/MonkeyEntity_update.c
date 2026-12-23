#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(s32);
void Entity_kill();
s32 func_0030FC4C();
s32 func_00310890();
s32 func_003108D4();
s32 func_00316174();
void func_00571E10();

void MonkeyEntity_update(void *arg0) {
    u8 sp[0x10];
    s32 temp_s0;
    void **temp_t7;

    func_00310890(M2C_FIELD(arg0, s32 *, 0x60));
    func_00571E10(sp, 0, 0);
    if (func_00316174(M2C_FIELD(arg0, void ***, 0x64), (*(s32 *)(sp + 0))) == 0) {
        func_003108D4(M2C_FIELD(arg0, s32 *, 0x60));
    } else {
        Entity_kill(arg0);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x64);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x60);
        if (temp_s0 != 0) {
            func_0030FC4C(temp_s0);
            _ZdlPv(temp_s0);
        }
        M2C_FIELD(arg0, void ***, 0x64) = NULL;
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
    }
}
