#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, const QuadwordPair *);
M2C_UNK func_00373D30(void ***);
M2C_UNK func_00385258(void ***);
extern void *Entity_vtable;
extern M2C_UNK D_006A3298;
extern void *BarrelEntity_vtable;
extern QuadwordPair D_00715D30;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void ***temp_s0;
    void ***temp_s0_2;
    void ***temp_s0_3;
    void **temp_a0;

    M2C_FIELD(object, void ***, 0) = &BarrelEntity_vtable;
    temp_s0 = M2C_FIELD(object, void ****, 0x27C);
    if (temp_s0 != NULL) {
        func_00373D30(temp_s0);
        _ZdlPv(temp_s0);
        M2C_FIELD(object, void ****, 0x27C) = NULL;
    }
    temp_s0_2 = M2C_FIELD(object, void ****, 0x278);
    if (temp_s0_2 != NULL) {
        func_00385258(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    if (M2C_FIELD(object, s32 *, 0x1EC) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_00715D30, &key)), M2C_FIELD(object, s32 *, 0x1EC));
    }
    temp_s0_3 = M2C_FIELD(object, void ****, 0x154);
    if (temp_s0_3 != NULL) {
        temp_a0 = *temp_s0_3;
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        _ZdlPv(temp_s0_3);
    }
    M2C_FIELD(object, M2C_UNK **, 0x290) = &D_006A3298;
    M2C_FIELD(object, void ***, 0) = &Entity_vtable;
}

void BarrelEntity_destruct(void *object)
{
    release_members(object);
}

void BarrelEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
