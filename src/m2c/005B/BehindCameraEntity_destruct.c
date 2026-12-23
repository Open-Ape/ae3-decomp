#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);
void func_0037D6B8(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK BehindCameraEntity_vtable;

void BehindCameraEntity_destruct(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &BehindCameraEntity_vtable;
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA8));
    func_0037D6B8(arg0 + 0xAC);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
