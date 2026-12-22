#include "common.h"
#include "m2c_macros.h"

void *func_00221CC4();                          /* extern */
M2C_UNK func_00288798();                            /* extern */

s32 func_0052DFA8(void *arg0) {
    void *temp_t6;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_t7, u8 *, 4) = (u8) M2C_FIELD(temp_t7, u8 *, 5);
    M2C_FIELD(M2C_FIELD(temp_t7, void **, 0), void (**)(void *), 8)(temp_t7);
    temp_t6 = M2C_FIELD(arg0, void **, 0x30);
    if (M2C_FIELD(temp_t6, u8 *, 5) == 0) {
        return func_00221CC4(temp_t6);
    }
    M2C_FIELD(M2C_FIELD(temp_t6, void **, 0), void (**)(void *), 0xC)(temp_t6);
    func_00288798();
    return 0;
}
