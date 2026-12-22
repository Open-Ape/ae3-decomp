#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00320B54(M2C_UNK **, M2C_UNK *, s32);  /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_00697010;

M2C_UNK **func_00321720(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x460);
    func_00320B54(temp_v0, &D_00697010, arg0);
    return temp_v0;
}
