#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void * entities_findByName();
extern s128 D_0071B200; /* "Trigger" */

void State_dependdoor_onFirstUpdate(void *arg0) {
    u8 *dest = (u8 *)arg0 + 0x41;
    register u8 var_v0 asm("v0"); /* matching device: byte returned by accessor */
    Entity *entity;
    /* matching device: keep temp_v0_2 in v0 across its uses. */
    register void *temp_v0_2 asm("v0");

    entity = entities_findByName(M2C_FIELD(arg0, u8 **, 0x14) + 0x180);
    if (entity != NULL) {
        temp_v0_2 = entity->vtable->query(entity, D_0071B200);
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
