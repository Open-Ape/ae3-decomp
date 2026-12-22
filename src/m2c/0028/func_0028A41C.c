#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B3C48();         /* extern */
extern s32 D_0064942C;

void func_0028A41C(M2C_UNK ***arg0) {
    M2C_UNK **temp_t6;

    s32 *p = (s32 *)*arg0;
    s32 g = D_0064942C;
    s32 b = p[1];
    s32 a = p[0];
    func_003B3C48(g, a, b);
    return;
}
