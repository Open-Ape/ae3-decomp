#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00381320(void *);
M2C_UNK func_005D09F0(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK CounterSwitchEntity_vtable;
extern QuadwordPair D_00717680;

void CounterSwitchEntity_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &CounterSwitchEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x2B0);
    if (temp_s0 != NULL) {
        func_00381320(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00717680)), M2C_FIELD(arg0, s32 *, 0x6C));
    func_005D09F0(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
