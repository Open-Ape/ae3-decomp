#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();
void func_0037D6B8();
M2C_UNK func_0041A3B0();
extern void *Entity_vtable;
extern void *BehindCameraEntity_vtable;

void BehindCameraEntity_delete(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void ***, 0) = &BehindCameraEntity_vtable;
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA8));
    func_0037D6B8((u8 *)var_s0 + 0xAC);
    M2C_FIELD(var_s0, void ***, 0) = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
