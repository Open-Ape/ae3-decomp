#include "common.h"
#include "m2c_macros.h"

void **getPlayer();
extern s128 D_0071C8D0;

void ScalesEntity_interact(void) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = getPlayer();
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071C8D0);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(*temp_v0_2, void (**)(void **), 0x10)(temp_v0_2);
        }
    }
}
