#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);
M2C_UNK func_00626C68(void **);
M2C_UNK func_00626C70(void *);
M2C_UNK func_00626D48(void *, void *);
extern M2C_UNK D_006B4090;
void _ZdlPv(void *);

void func_005B98B4(void *object) {
    u8 scratch[0x10];
    void **member;
    void **second_member;
    void *self;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006B4090;
    member = self + 0x20;
    second_member = self + 0x1C;
    func_00626D48(M2C_FIELD(object, u8 **, 0x20) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(member);
    func_00626D48(M2C_FIELD(self, u8 **, 0x1C) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(second_member);
    func_001EF33C(self);
    _ZdlPv(object);
}
