#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_0020B944(s32);
void func_0027F8B4(s32, void *);
s32 func_00281870();
s32 func_00281994(s32);
void func_00332734(void *);
extern s32 D_00697210;
extern M2C_UNK D_006B3028;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3028;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x1D0);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    func_0027F8B4(func_00281994(func_00281870()), arg0 + 0x1E0);
    D_00697210 = 0;
    func_00332734(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_0059F4A8(void *arg0) {
    destroy(arg0, 0);
}

void func_0059F514(void *arg0) {
    destroy(arg0, 1);
}
