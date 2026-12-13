#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378B88(void ***);
M2C_UNK func_0037D6B8(void *);
M2C_UNK func_005DD610(void *);
extern void *D_006A2E98;
extern void *D_006B5188;
extern QuadwordPair D_00718950;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    void ***temp_s0;
    void ***temp_s0_2;
    void **temp_t7;

    M2C_FIELD(object, void ***, 0) = &D_006B5188;
    temp_s0 = M2C_FIELD(object, void ****, 0x124);
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        _ZdlPv(temp_s0);
    }
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00718950)), M2C_FIELD(object, s32 *, 0x128));
    temp_s0_2 = M2C_FIELD(object, void ****, 0x158);
    if (temp_s0_2 != NULL) {
        func_00378B88(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    func_0037D6B8(((u8 *)object + 0x1D0));
    func_005DD610(((u8 *)object + 0x1A0));
    M2C_FIELD(object, void ***, 0) = &D_006A2E98;
}

void func_005DE6E8(void *object)
{
    release_members(object);
}

void func_005DE7B8(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
