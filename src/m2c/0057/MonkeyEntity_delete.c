#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0030FC4C();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK MonkeyEntity_vtable;

void MonkeyEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MonkeyEntity_vtable;
    if (M2C_FIELD(arg0, M2C_UNK ***, 0x60) != NULL) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x64);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x60);
        if (temp_s0 != NULL) {
            func_0030FC4C(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
