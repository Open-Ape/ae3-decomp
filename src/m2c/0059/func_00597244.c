#include "common.h"
#include "m2c_macros.h"

void func_003466E4(void *, s32, s32);
M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_00325A74(void *);                      /* extern */
extern void *D_006971D8;
extern M2C_UNK D_006B2B10;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2B10;
    if (D_006971D8 != NULL) {
        M2C_FIELD(D_006971D8, s32 *, 0xDC) = 0;
        M2C_FIELD(D_006971D8, f32 *, 0xE0) = 0.4f;
    }
    func_003466E4(M2C_FIELD(arg0, void **, 0x20), 0, 0);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x168);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0x14)(temp_t7);
    }
    func_00325A74(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_005971C4(void *arg0) {
    destroy(arg0, 0);
}

void func_00597244(void *arg0) {
    destroy(arg0, 1);
}
