#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern f32 D_00635488;

void func_0054ABF8(void *arg0) {
    if (!((M2C_FIELD(arg0, u8 *, 0x84) ^ 1) & 1 & 0xFF)) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) - D_00635488);
    }
}
