#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220(void *);
M2C_UNK func_00275C90(M2C_UNK **);
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSHostageEntity_vtable;

void MGSHostageEntity_destruct(void *arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSHostageEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x114);
    if (temp_s0 != NULL) {
        func_00275C90(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_00165220(arg0 + 0xA0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
