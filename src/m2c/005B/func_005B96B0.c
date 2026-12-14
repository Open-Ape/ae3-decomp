#include "common.h"
#include "m2c_macros.h"

void func_001EF33C(void *);
void func_00626C68(void **);
void func_00626C70(void *);
void func_00626D48(void *, void *);
extern M2C_UNK D_006B3FE8;
void func_001F2580(void **);

void func_005B96B0(void *object) {
    u8 scratch[0x10];
    void **member;
    void **second_member;
    void *self;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006B3FE8;
    member = self + 0x24;
    second_member = self + 0x1C;
    func_00626D48(M2C_FIELD(object, u8 **, 0x24) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(member);
    func_00626D48(M2C_FIELD(self, u8 **, 0x1C) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(second_member);
    func_001F2580(self + 0x18);
    func_001EF33C(self);
    _ZdlPv(object);
}
