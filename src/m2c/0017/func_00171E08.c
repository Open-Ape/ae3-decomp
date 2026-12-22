#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018BFA4(void *, s128 *);              /* extern */
s128 *func_00275FF8(void *);                        /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_00171E08(void *arg0) {
    func_0018BFA4(arg0 + 0xBC0, func_00275FF8(M2C_FIELD(arg0, void **, 0x34)));
    return 0;
}
