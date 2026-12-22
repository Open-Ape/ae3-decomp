#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00125124(s32);                         /* extern */
M2C_UNK func_00132930(M2C_UNK **);                  /* extern */
M2C_UNK func_00132988(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
s32 func_00497C90(M2C_UNK);                         /* extern */
extern M2C_UNK **D_006A5A98;

void func_0049821C(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    func_00132988(D_006A5A98, 4);
    func_00125124(func_00497C90(0));
}
