#include "common.h"
#include "m2c_macros.h"

/* Called when the swing has touched something; a real hit uses up one of the hits that the swing may still make. */
void SwingHit_onHit(void *arg0, s32 arg1) {
    void *temp_t6;

    if ((arg1 ^ 1) == 0) {
        temp_t6 = M2C_FIELD(arg0, void **, 0x60);
        M2C_FIELD(temp_t6, s32 *, 0xC8) = (s32) (M2C_FIELD(temp_t6, s32 *, 0xC8) - 1);
    }
}
