#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_001E8380(M2C_UNK *);
M2C_UNK func_00252B8C(s32, M2C_UNK *);
s32 func_00252E1C();
M2C_UNK func_00254FF0(void *);
M2C_UNK func_0025A9DC(void *);
M2C_UNK func_0025B5F0(void *);
M2C_UNK func_0025C26C(void *);
M2C_UNK func_0025D548(void *);
M2C_UNK func_00267658(void);
s32 func_00281870();
M2C_UNK func_002818B8(s32, const QuadwordPair *);
M2C_UNK func_002819B0(s32, const QuadwordPair *);
extern void *D_0064968C;
extern M2C_UNK D_006B0960;
extern M2C_UNK D_00701550;
extern QuadwordPair D_00701700;
extern QuadwordPair D_00701720;
extern M2C_UNK D_00701740;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;

    M2C_FIELD(object, M2C_UNK **, 0) = &D_006B0960;
    temp_a0 = M2C_FIELD(object, void ***, 0x240);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    if (M2C_FIELD(object, void **, 0x254) != NULL) {
        func_00267658();
        temp_s0 = M2C_FIELD(object, void **, 0x254);
        if (temp_s0 != NULL) {
            func_00254FF0(temp_s0);
            _ZdlPv(temp_s0);
        }
        M2C_FIELD(object, void **, 0x254) = NULL;
        func_002819B0(func_00281870(), (key = D_00701700, &key));
        func_002818B8(func_00281870(), (key = D_00701720, &key));
    }
    func_001E8380(&D_00701550);
    func_00252B8C(func_00252E1C(), &D_00701740);
    temp_s0_2 = D_0064968C;
    if (temp_s0_2 != NULL) {
        func_0025C26C(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    D_0064968C = NULL;
    temp_s0_3 = M2C_FIELD(object, void **, 0x244);
    if (temp_s0_3 != NULL) {
        func_0025D548(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    func_0025A9DC(object + 0x260);
    func_0025B5F0(object);
}

void func_00554CD4(void *object)
{
    release_members(object);
}

void func_00554E28(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
