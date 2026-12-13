#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);
M2C_UNK func_0041A3B0(void *);
M2C_UNK func_0049C148(void *);
M2C_UNK func_00626C70(void *);
M2C_UNK func_00626D48(void *, void *);
extern M2C_UNK D_006AD6C0;
extern M2C_UNK D_006AD780;
void _ZdlPv(void *);

void func_001F1000(void *object) {
    u8 scratch[0x10];
    void *self;
    void *member;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AD6C0;
    member = self + 0x14;
    func_0041A3B0(M2C_FIELD(object, void **, 0x28));
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AD780;
    func_00626D48(M2C_FIELD(self, u8 **, 0x14) - 0xC, scratch);
    func_00626C70(scratch);
    func_0049C148(member);
    func_001EF33C(self);
    _ZdlPv(object);
}
