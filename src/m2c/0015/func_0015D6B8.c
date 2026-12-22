#include "common.h"
#include "m2c_macros.h"

M2C_UNK *(***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
extern void **(***D_0063D564)(M2C_UNK);

typedef struct {
    u8 pad0[0x28];
    struct Obj **unk28;
} Inner;
typedef struct Obj {
    u8 pad0[0x40];
    u8 unk40;
    u8 unk41;
    u8 pad42[2];
    s32 unk44;
    Inner *unk48;
} Obj;

void func_0015D6B8(Obj *arg0, s32 (***arg1)(M2C_UNK)) {
    void **temp_t7;

    temp_t7 = (void **)arg0->unk48->unk28;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    arg0->unk48->unk28 = (void *)(**arg1)(arg1);
    arg0->unk44 = 0;
    arg0->unk41 = 0;
    arg0->unk40 = 0;
}
