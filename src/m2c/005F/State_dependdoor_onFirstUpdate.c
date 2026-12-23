#include "common.h"
#include "m2c_macros.h"

void * entities_find_0020B150();
extern s128 D_0071B200;

void State_dependdoor_onFirstUpdate(void *arg0) {
    u8 *dest = (u8 *)arg0 + 0x41;
    register u8 var_v0 asm("v0"); /* matching device: byte returned by accessor */
    void **temp_v0;
    /* matching device: keep temp_v0_2 in v0 across its uses. */
    register void *temp_v0_2 asm("v0");

    temp_v0 = entities_find_0020B150(M2C_FIELD(arg0, u8 **, 0x14) + 0x180);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_0071B200);
        u8 *entry = temp_v0_2;
        if (temp_v0_2 == NULL) {
            var_v0 = 0;
        } else {
            var_v0 = entry[4];
        }
    } else {
        var_v0 = 0;
    }
    *dest = var_v0;
}
