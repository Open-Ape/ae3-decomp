#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378190(void *);
M2C_UNK func_00378B88(void *);
extern M2C_UNK State_energycharger_vtable;
extern QuadwordPair D_0071B400;
extern QuadwordPair D_0071B420;

void State_energycharger_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_energycharger_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x40);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x44) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_0071B400)), M2C_FIELD(arg0, s32 *, 0x44));
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_0071B420)), M2C_FIELD(arg0, s32 *, 0x48));
    }
    func_00378190(arg0);
    _ZdlPv(arg0);
}
