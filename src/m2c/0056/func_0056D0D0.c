#include "common.h"
#include "m2c_macros.h"

s32 EntityHandle_isValid(void *);
int func_0020B468(void *);
void _ZdlPv(void *);
void EntityHandle_destruct(void *);
extern char D_006B12E0[];
extern char D_006B0C40[];

static inline u8 IsIdle(void *h) {
    return M2C_FIELD((void *)func_0020B468(h), u32 *, 0x4C) < 2;
}

void func_0056D0D0(void *arg0) {
    void **temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, void **, 0) = D_006B12E0;
    temp_s0 = (u8 *)arg0 + 0x30;
    if (EntityHandle_isValid(temp_s0) != 0 && IsIdle(temp_s0)) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x38);
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    EntityHandle_destruct(temp_s0);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, void **, 0) = D_006B0C40;
    _ZdlPv(arg0);
}
