#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0028419C();                            /* extern */
M2C_UNK func_0053FCF8();                            /* extern */

void func_0053F1A4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) != 0 && M2C_FIELD(arg0, u8 *, 0x40) == 0) {
        func_0053FCF8(arg0);
    }
    func_0028419C();
}
