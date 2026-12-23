#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001056EC();
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK boss_Manager_vtable;

void boss_Manager_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Manager_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
    if (temp_s0 != NULL) {
        func_0010C5D0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_001056EC();
    func_0010DA3C();
    func_0010DDA8();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
