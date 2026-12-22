#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK **func_0041B800();           /* extern */
void func_0057BA98(void *, s32, s32, s32);   /* extern */

void *func_00317538(s32 arg0, s32 arg1, u8 arg2) {
    void *p = func_0041B800(0x70);
    func_0057BA98(p, arg0, arg1, arg2);
    return p;
}
