#include "game/entity/ReviveEntity.h"
#include "name_compare.h"

extern s128 D_0071BDB0; /* "iReviveEntity" */

extern "C" void *ReviveEntity_query(ReviveEntity *self, s128 interface) {
    void *part;

    part = 0;
    if (sameName(interface, D_0071BDB0)) {
        part = self->fA0;
    }
    return part;
}
