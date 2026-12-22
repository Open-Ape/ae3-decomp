#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0010CE28();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK *D_006A3280;
extern M2C_UNK D_006A4C98;

static inline __attribute__((always_inline)) void destroy(u8 *arg0, int release) {
    *(void **)(arg0 + 0x270) = &D_006A3280;
    *(void **)(arg0 + 0) = &D_006A4C98;
    *(void **)(arg0 + 0x220) = &D_006A3280;
    func_0010CE28(arg0 + 0x140);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00475158(u8 *arg0) {
    destroy(arg0, 0);
}

void func_004751A4(u8 *arg0) {
    destroy(arg0, 1);
}
