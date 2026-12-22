#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C314();                      /* extern */
M2C_UNK func_0035466C();                      /* extern */
void *func_0041B800();                       /* extern */

void func_0033C2B4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, void **, 8) != NULL) {
        func_0033C314(arg0);
    }
    temp_v0 = func_0041B800(4);
    func_0035466C(temp_v0);
    M2C_FIELD(arg0, void **, 8) = temp_v0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x18)(arg0);
}
