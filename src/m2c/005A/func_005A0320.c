#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0020BD78(void *, M2C_UNK, f32);        /* extern */
void *func_0032161C();                              /* extern */
M2C_UNK func_00344728(s32);                         /* extern */
M2C_UNK func_00351358(void *);                      /* extern */
M2C_UNK func_00352CA4(s32);                         /* extern */
extern s32 D_0069721C;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3168;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3168;
    if (D_0069721C != 0) {
        func_00352CA4(D_0069721C + 0x80);
    }
    func_00344728(M2C_FIELD(arg0, s32 *, 0x20));
    func_0020BD78(arg0 + 0x40, 0, 0.17f);
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x70));
    M2C_FIELD(func_0032161C(), s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_005A0294(void *arg0) {
    destroy(arg0, 0);
}

void func_005A0320(void *arg0) {
    destroy(arg0, 1);
}
