#include "common.h"
#include "placeholder.h"

extern "C" void _ZdlPv__0018887C(void *) __asm__("_ZdlPv");
extern "C" s32 Puppet_destruct__0018887C(void *) __asm__("Puppet_destruct");
extern "C" u8 *Puppet_getMatrix(void *);
extern "C" s32 MonkeyEntity_create(void *, s128, s128, s32, s32, s32, s32);

/* If a rider puppet exists, attempts to spawn an independent monkey at its position and facing, then destroys the
 * mounted puppet. */
extern "C" void enemy_MonkeyRider_dismount(u8 *arg0) {
    s128 temp_16;
    u8 *temp_15;
    u8 *temp_16_2;

    temp_15 = FIELD(arg0, u8 *, 8);
    if (temp_15 != 0) {
        temp_16 = FIELD(temp_15, s128, 0x50);
        MonkeyEntity_create(arg0 + 0x2d0, FIELD(Puppet_getMatrix(temp_15), s128, 0x30), temp_16, 0, 0, 0, 0);
        temp_16_2 = FIELD(arg0, u8 *, 8);
        if (temp_16_2 != 0) {
            Puppet_destruct__0018887C(temp_16_2);
            _ZdlPv__0018887C(temp_16_2);
        }
        FIELD(arg0, u8 *, 8) = 0;
    }
}
