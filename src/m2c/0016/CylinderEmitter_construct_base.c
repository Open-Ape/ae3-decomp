#include "common.h"
#include "m2c_macros.h"

extern s8 CylinderEmitter_vtable;
extern M2C_UNK D_006CDEF8;

void func_00161F08(void *, s32, void *);
void CylinderEmitter_construct_base(s8 **arg0, s32 arg1) {
    func_00161F08(arg0, arg1, &D_006CDEF8);
    *arg0 = &CylinderEmitter_vtable;
    func_0016984C((u8 *)arg0 + 0x380);
}
