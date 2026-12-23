#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378B88(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK CannonEntity_vtable;
extern QuadwordPair D_00716F60;
extern QuadwordPair D_00716F80;
extern QuadwordPair D_00716FA0;

void CannonEntity_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &CannonEntity_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x480);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00716F60)), M2C_FIELD(arg0, s32 *, 0x9E4));
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00716F80)), M2C_FIELD(arg0, s32 *, 0x9E8));
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00716FA0)), M2C_FIELD(arg0, s32 *, 0x9EC));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
