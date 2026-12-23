#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_0025E9EC(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, const QuadwordPair *);
M2C_UNK func_00376088(void *);
M2C_UNK func_00378B88(void *);
void func_0037D6B8(void *);
M2C_UNK func_00381D38(void *);
M2C_UNK func_00383170(void *);
M2C_UNK func_00385258(void *);
M2C_UNK func_005FBFE8(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK RangeSwitchEntity_vtable;
extern QuadwordPair D_0071B970;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;

    M2C_FIELD(object, M2C_UNK **, 0) = &RangeSwitchEntity_vtable;
    temp_s0 = M2C_FIELD(object, void **, 0x8C4);
    if (temp_s0 != NULL) {
        func_00383170(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_a0 = M2C_FIELD(object, void ***, 0x8C0);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    temp_s0_2 = M2C_FIELD(object, void **, 0x8BC);
    if (temp_s0_2 != NULL) {
        func_00385258(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    if (M2C_FIELD(object, s32 *, 0x64C) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_0071B970, &key)), M2C_FIELD(object, s32 *, 0x64C));
    }
    temp_s0_3 = M2C_FIELD(object, void **, 0x644);
    if (temp_s0_3 != NULL) {
        func_00378B88(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    temp_s0_4 = M2C_FIELD(object, void **, 0x640);
    if (temp_s0_4 != NULL) {
        func_00378B88(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s0_5 = M2C_FIELD(object, void **, 0x648);
    if (temp_s0_5 != NULL) {
        func_00378B88(temp_s0_5);
        _ZdlPv(temp_s0_5);
    }
    func_00381D38(object + 0x8C8);
    func_00376088(object + 0x8B4);
    func_0025E9EC(object + 0x870);
    func_0037D6B8(object + 0x864);
    func_005FBFE8(object + 0x5F0);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void RangeSwitchEntity_destruct(void *object)
{
    release_members(object);
}

void RangeSwitchEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
