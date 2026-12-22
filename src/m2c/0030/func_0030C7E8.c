#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
M2C_UNK func_0036F178();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00558B08();                         /* extern */
M2C_UNK func_00558B10();                      /* extern */

void func_0030C7E8(u8 **arg0) {
    u8 *s1;
    void *s0;

    s1 = *arg0;
    if (s1 != NULL) {
        s0 = *(void **)s1;
        if (s0 != NULL) {
            func_00558B08(s0);
            func_0041A3B0(s0);
        }
        func_0041A3B0(*(void **)(s1 + 0x14));
        func_0041A3B0(*(void **)(s1 + 0x18));
        func_00558B10(s1 + 0x1C);
        func_0036F178(s1 + 4);
        func_0041A3B0(s1);
    }
}
