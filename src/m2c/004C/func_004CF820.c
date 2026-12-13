#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148(void *);
M2C_UNK func_004A0410(void *);
M2C_UNK func_00626C70(void *);
M2C_UNK func_00627FC0(void *, void *);
extern M2C_UNK D_006AD860;
void _ZdlPv(void *);

void func_004CF820(void *object) {
    u8 scratch[0x10];
    s32 temp_t5;
    s32 temp_t5_2;
    s32 temp_t5_3;
    void *temp_t6;
    void *temp_t6_2;
    void *temp_t6_3;
    void *self;
    void *member;
    void *second_member;
    void *third_member;

    self = object;
    member = object + 0x18;
    second_member = self + 0x14;
    M2C_FIELD(object, M2C_UNK **, 0) = &D_006AD860;
    third_member = self + 4;
    temp_t6 = M2C_FIELD(object, void **, 0x18);
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0(temp_t6 - 0xC, scratch);
    }
    func_00626C70(scratch);
    func_0049C148(member);
    temp_t6_2 = M2C_FIELD(self, void **, 0x14);
    temp_t5_2 = M2C_FIELD(temp_t6_2, s32 *, -4);
    M2C_FIELD(temp_t6_2, s32 *, -4) = (s32) (temp_t5_2 - 1);
    if (temp_t5_2 <= 0) {
        func_00627FC0(temp_t6_2 - 0xC, scratch);
    }
    func_00626C70(scratch);
    func_0049C148(second_member);
    func_004A0410(self + 8);
    temp_t6_3 = M2C_FIELD(self, void **, 4);
    temp_t5_3 = M2C_FIELD(temp_t6_3, s32 *, -4);
    M2C_FIELD(temp_t6_3, s32 *, -4) = (s32) (temp_t5_3 - 1);
    if (temp_t5_3 <= 0) {
        func_00627FC0(temp_t6_3 - 0xC, scratch);
    }
    func_00626C70(scratch);
    func_0049C148(third_member);
    _ZdlPv(object);
}
