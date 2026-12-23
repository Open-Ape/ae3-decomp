#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378B88();
void func_0037D6B8();
M2C_UNK func_0038A93C();
M2C_UNK func_0041A3B0();
M2C_UNK func_005D03FC();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ControllerEntity_vtable;

void ControllerEntity_destruct(void *arg0) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &ControllerEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x70);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0xF0);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    func_0038A93C(arg0 + 0x100);
    func_0037D6B8(arg0 + 0xF4);
    func_005D03FC(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
