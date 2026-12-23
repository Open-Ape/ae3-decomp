#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, const QuadwordPair *);
M2C_UNK func_00376088(void *);
void func_0037D6B8(void *);
M2C_UNK func_00381320(void *);
M2C_UNK func_005C72C8(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ButtonEntity_vtable;
extern QuadwordPair D_00716CA0;
extern QuadwordPair D_00716CC0;
extern QuadwordPair D_00716CE0;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_a0;
    void *temp_s0;

    M2C_FIELD(object, M2C_UNK **, 0) = &ButtonEntity_vtable;
    temp_a0 = M2C_FIELD(object, void ***, 0x47C);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    temp_s0 = M2C_FIELD(object, void **, 0x3C4);
    if (temp_s0 != NULL) {
        func_00381320(temp_s0);
        _ZdlPv(temp_s0);
    }
    if (M2C_FIELD(object, s32 *, 0x26C) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_00716CA0, &key)), M2C_FIELD(object, s32 *, 0x26C));
    }
    if (M2C_FIELD(object, s32 *, 0x3BC) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_00716CC0, &key)), M2C_FIELD(object, s32 *, 0x3BC));
    }
    if (M2C_FIELD(object, s32 *, 0x3C0) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_00716CE0, &key)), M2C_FIELD(object, s32 *, 0x3C0));
    }
    func_00376088(object + 0x470);
    func_0037D6B8(object + 0x45C);
    func_005C72C8(object + 0x250);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void ButtonEntity_destruct(void *object)
{
    release_members(object);
}

void ButtonEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
