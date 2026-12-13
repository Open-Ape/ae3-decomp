#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0020BD78(void *, M2C_UNK, f32);        /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_004EB4A8(void *);                      /* extern */
extern M2C_UNK D_006AE4C8;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE4C8;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x200)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x200)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x204)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x204)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x208)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x208)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x20C)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x20C)));
    }
    func_0020BD78(arg0 + 0x1B0, 0, 0.8f);
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x180));
    func_004EB4A8(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_00225B78(void *arg0) {
    destroy(arg0, 0);
}

void func_00225C5C(void *arg0) {
    destroy(arg0, 0);
}

void func_00225D40(void *arg0) {
    destroy(arg0, 1);
}
