#include "game/entity/ReviveEntity.h"
#include "mmi.h"

extern s128 D_0071BDB0;

extern "C" void *ReviveEntity_query(ReviveEntity *self, s128 interface) {
    void *part;

    part = 0;
    if (EQ128(interface, D_0071BDB0) != 0) {
        part = self->fA0;
    }
    return part;
}
