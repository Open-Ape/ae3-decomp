#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK EntityHandle_destruct(void *);
M2C_UNK func_00238B50(void **);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, const QuadwordPair *);
M2C_UNK func_00378B88(void *);
void func_0037D6B8(void *);
M2C_UNK func_005BAD80(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK AttrVolSwitchEntity_vtable;
extern QuadwordPair D_007159A0;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_t7;
    void **temp_t7_2;
    void *temp_s0;

    M2C_FIELD(object, M2C_UNK **, 0) = &AttrVolSwitchEntity_vtable;
    func_00238B50(M2C_FIELD(object, void ***, 0x46C));
    temp_t7 = M2C_FIELD(object, void ***, 0x46C);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    temp_s0 = M2C_FIELD(object, void **, 0x468);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_002801EC(func_0028197C(func_00281870(), (key = D_007159A0, &key)), M2C_FIELD(object, s32 *, 0x230));
    temp_t7_2 = M2C_FIELD(object, void ***, 0xA0);
    if (temp_t7_2 != NULL) {
        M2C_FIELD(*temp_t7_2, void (**)(void **), 0xC)(temp_t7_2);
    }
    func_0037D6B8(object + 0x478);
    EntityHandle_destruct(object + 0x460);
    func_005BAD80(object + 0x58);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void AttrVolSwitchEntity_destruct(void *object)
{
    release_members(object);
}

void AttrVolSwitchEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
