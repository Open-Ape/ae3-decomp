#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

int getGenie();
extern s128 D_00706E80; /* "genie" */

s32 DummyMonkeyEntity_seesGenie(void *arg0) {
    s32 var_t7;
    Entity *entity;
    GeniePart *genie;

    entity = (Entity *)getGenie();
    if (entity == NULL) {
        return 0;
    }
    genie = entity->vtable->query(entity, D_00706E80);
    var_t7 = 0;
    if ((genie != NULL) && !(genie->radius <= 0.0f)) {
        var_t7 = genie->vtable->contains(genie, M2C_FIELD(arg0, s128 *, 0x30)) & 0xFF;
    }
    return var_t7;
}
