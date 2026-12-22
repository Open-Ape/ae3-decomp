#include "common.h"
#include "m2c_macros.h"

void free(s32);                                  /* extern */
M2C_UNK func_00253F20();                         /* extern */
void func_0023FFB4(void *);                     /* static */

s32 func_0023FF28(void *arg0) {
    s32 p;
    func_0023FFB4(arg0);
    func_00253F20((u8 *)arg0 + 0xC);
    p = M2C_FIELD(arg0, s32 *, 0);
    if (((M2C_FIELD(arg0, s32 *, 8) - p) >> 2) != 0) {
        free(p);
    }
}
