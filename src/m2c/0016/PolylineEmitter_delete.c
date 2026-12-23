#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00161F70();
M2C_UNK func_001661EC();
M2C_UNK func_0041A3B0();
extern s8 PolylineEmitter_vtable;
extern s8 D_006A6118;

void PolylineEmitter_delete(s8 **arg0) {
    s8 **var_s0;

    M2C_FIELD(arg0, s8 **, 0) = &PolylineEmitter_vtable;
    var_s0 = arg0;
    M2C_FIELD(arg0, s8 **, 0x380) = &D_006A6118;
    func_001661EC((u8 *)arg0 + 0x380);
    func_00161F70(var_s0);
    func_0041A3B0(var_s0);
    return;
}
