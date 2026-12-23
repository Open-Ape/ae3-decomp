#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8(s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK Liq_vtable;

void Liq_destruct(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Liq_vtable;
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x8C));
    func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x90));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
