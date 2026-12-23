#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010BC58();
M2C_UNK boss_Manager_update();
void **getPlayer();
struct Entry *func_0047EB04(s32);
extern s128 D_006C24F0;

void boss_Manager_006A5378_update(void *arg0) {
    s32 (***temp_v0_2)(M2C_UNK);
    void **temp_v0;

    boss_Manager_update(arg0);
    temp_v0 = getPlayer();
    temp_v0_2 = M2C_FIELD(*temp_v0, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_v0, D_006C24F0);
    if (temp_v0_2 != NULL) {
        if ((**temp_v0_2)(temp_v0_2) == 0xC) {
            func_0010BC58();
        }
    }
}
