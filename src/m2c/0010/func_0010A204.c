#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0020AF68();                      /* extern */
void *func_0020B130();                        /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern M2C_UNK D_006B9A00;

void func_0010A204(void) {
    u8 sp[0x20];
    void *temp_v0;

    func_0035AB88(sp, &D_006B9A00);
    temp_v0 = func_0020B130(sp);
    if (temp_v0 != NULL) {
        if (M2C_FIELD(temp_v0, u8 *, 0x66) != 1) {
            func_0020AF68(temp_v0);
        }
    }
}
