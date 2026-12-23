#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00377784(s32);
M2C_UNK func_003777C4();
extern M2C_UNK Entity_vtable;
extern M2C_UNK GuideEntity_vtable;

void GuideEntity_destruct(void *arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &GuideEntity_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_t6 != 0) {
        func_00377784(temp_t6);
        M2C_FIELD(arg0, s32 *, 0x110) = 0;
    }
    func_003777C4();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
