#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00161F08(s8 **, s32, void *);
extern s8 PolylineEmitter_vtable;
extern M2C_UNK D_006CDFD8;

void PolylineEmitter_construct(s8 **arg0, s32 arg1) {
    func_00161F08(arg0, arg1, &D_006CDFD8);
    *arg0 = &PolylineEmitter_vtable;
    func_0016AF48((u8 *)arg0 + 0x380);
}
