#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_00240E50(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378B88(void *);
M2C_UNK func_00610614(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ScalesEntity_vtable;
extern QuadwordPair D_0071C900;

void ScalesEntity_delete(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &ScalesEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x1C0);
    if (temp_s0 != NULL) {
        func_00240E50(temp_s0);
        _ZdlPv(temp_s0);
        M2C_FIELD(arg0, void **, 0x1C0) = NULL;
    }
    if (M2C_FIELD(arg0, s32 *, 0x2D4) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_0071C900)), M2C_FIELD(arg0, s32 *, 0x2D4));
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x214);
    if (temp_s0_2 != NULL) {
        func_00378B88(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    func_00610614(arg0 + 0x218);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
