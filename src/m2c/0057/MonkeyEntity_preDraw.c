#include "common.h"
#include "m2c_macros.h"

void Entity_kill(void *);
M2C_UNK func_0030FC4C(s32);
M2C_UNK _ZdlPv(void *);
void func_00310664(void *);

void MonkeyEntity_preDraw(void *arg0) {
    void **temp_t7;
    void *temp_s0;
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x60);
    if (M2C_FIELD(temp_t6, u8 *, 0x3C) != 0) {
        Entity_kill(arg0);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x64);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        temp_s0 = M2C_FIELD(arg0, void **, 0x60);
        if (temp_s0 != NULL) {
            func_0030FC4C((s32) temp_s0);
            _ZdlPv(temp_s0);
        }
        M2C_FIELD(arg0, void ***, 0x64) = NULL;
        M2C_FIELD(arg0, void **, 0x60) = NULL;
    } else {
        func_00310664(temp_t6);
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x60), void **, 0x14), s128 *, 0x40);
    }
}
