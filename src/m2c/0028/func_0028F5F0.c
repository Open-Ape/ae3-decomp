#include "common.h"
#include "m2c_macros.h"

s32 free(s32);                                  /* extern */
M2C_UNK func_00522600();           /* extern */

static inline void dealloc_0028F5F0(s32 *p, s32 n) {
    if (n != 0) {
        free(*p);
    }
}

void func_0028F5F0(void *arg0) {
    s32 p;
    func_00522600(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), 0);
    p = M2C_FIELD(arg0, s32 *, 0);
    dealloc_0028F5F0(&p, (M2C_FIELD(arg0, s32 *, 8) - p) >> 2);
}
