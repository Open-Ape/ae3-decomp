#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010BC58();                            /* extern */
M2C_UNK func_00111D64();                            /* extern */
void **func_00221644();                             /* extern */
struct Entry *func_0047EB04(s32);                             /* extern */
extern s128 D_006C24F0;

void func_00487A0C(void *arg0) {
    s32 (***temp_v0_2)(M2C_UNK);
    void **temp_v0;

    func_00111D64(arg0);
    temp_v0 = func_00221644();
    temp_v0_2 = M2C_FIELD(*temp_v0, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_v0, D_006C24F0);
    if (temp_v0_2 != NULL) {
        if ((**temp_v0_2)(temp_v0_2) == 0xC) {
            func_0010BC58();
        }
    }
}
