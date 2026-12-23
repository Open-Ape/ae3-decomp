#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, const QuadwordPair *);
void func_0037D6B8(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK CollidableEntity_vtable;
extern QuadwordPair D_00717560;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_t6;
    void **temp_t7;

    M2C_FIELD(object, M2C_UNK **, 0) = &CollidableEntity_vtable;
    temp_t6 = M2C_FIELD(object, void ***, 0x270);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    if (M2C_FIELD(object, s32 *, 0x1A0) != 0) {
        func_002801EC(func_0028197C(func_00281870(), (key = D_00717560, &key)), M2C_FIELD(object, s32 *, 0x1A0));
    }
    temp_t7 = M2C_FIELD(object, void ***, 0x170);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    func_0037D6B8(object + 0x264);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void CollidableEntity_destruct(void *object)
{
    release_members(object);
}

void CollidableEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
