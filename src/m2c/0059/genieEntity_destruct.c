#include "common.h"
#include "m2c_macros.h"

void func_0037C898(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK genieEntity_vtable;

void genieEntity_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &genieEntity_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x68);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_0037C898(arg0 + 0x6A8);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
