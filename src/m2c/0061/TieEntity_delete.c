#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
void func_0037D6B8(void *);
M2C_UNK func_00615E18(void *);
M2C_UNK func_006169F8(s32, s32, M2C_UNK);
M2C_UNK func_00616A4C(s32, s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK TieEntity_vtable;
extern QuadwordPair D_0071CDA0;

void TieEntity_delete(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &TieEntity_vtable;
    if (M2C_FIELD(arg0, s32 *, 0x120) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_0071CDA0)), M2C_FIELD(arg0, s32 *, 0x120));
    }
    func_006169F8(M2C_FIELD(arg0, s32 *, 0x1A4), M2C_FIELD(arg0, s32 *, 0x1A8), 0);
    func_0037D6B8(arg0 + 0x1CC);
    func_00615E18(arg0 + 0x1B4);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x1A4);
    func_00616A4C(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, 0x1AC) - temp_t7) >> 2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
