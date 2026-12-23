#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378B88(void *);
void func_0037D6B8(void *);
M2C_UNK func_00381D38(void *);
M2C_UNK func_005D6A60(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK DropableEntity_vtable;
extern QuadwordPair D_00718060;

void DropableEntity_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &DropableEntity_vtable;
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00718060)), M2C_FIELD(arg0, s32 *, 0x3C0));
    temp_s0 = M2C_FIELD(arg0, void **, 0x410);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_0037D6B8(arg0 + 0x420);
    func_00381D38(arg0 + 0x41C);
    func_005D6A60(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
