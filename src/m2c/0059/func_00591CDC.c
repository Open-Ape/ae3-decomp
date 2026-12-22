#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0032BD54(void *, M2C_UNK);             /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern void *D_00697174;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2600;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006B2600;
    if (D_00697174 != NULL) {
        if (M2C_FIELD(D_00697174, s32 *, 0x3AC) == 3) {
            func_0032BD54(D_00697174, 0);
        }
    }
    *arg0 = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00591C78(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00591CDC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
