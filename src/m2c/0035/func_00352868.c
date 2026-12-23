#include "common.h"
#include "m2c_macros.h"

void *func_0020B468();
s32 EntityHandle_isValid();

static inline u8 func_00352868_ok(void *p) {
    return M2C_FIELD(p, u32 *, 0x4C) < 2U;
}

void **func_00352868(void *arg0) {
    void *p = (u8 *)arg0 + 0x60;

    if (EntityHandle_isValid(p) != 0) {
        if (func_00352868_ok(func_0020B468(p))) {
            return M2C_FIELD(arg0, void ***, 0x60);
        }
        return NULL;
    }
    return NULL;
}
