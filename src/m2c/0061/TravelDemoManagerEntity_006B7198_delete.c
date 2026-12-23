#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90(M2C_UNK **);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK TravelDemoManagerEntity_006B7198_vtable;

void TravelDemoManagerEntity_006B7198_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &TravelDemoManagerEntity_006B7198_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x98);
    if (temp_s0 != NULL) {
        func_00275C90(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
