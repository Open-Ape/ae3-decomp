#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK BananaTrapEntity_vtable;

void BananaTrapEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_t7;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &BananaTrapEntity_vtable;
    var_s1 = M2C_FIELD(arg0, M2C_UNK ***, 0xF8);
    M2C_FIELD(arg0, void **, 0x58) = (void *) ((u8 *)&BananaTrapEntity_vtable + 0x38);
    if (var_s1 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s1);
    func_0041A3B0(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, M2C_UNK ***, 0x94);
    if (temp_t7 == NULL) {
        goto block_4;
    }
    func_0041A3B0(temp_t7);
block_4:
    M2C_FIELD(var_s0, M2C_UNK ***, 0x94) = NULL;
    M2C_FIELD(var_s0, M2C_UNK ***, 0xF8) = NULL;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
