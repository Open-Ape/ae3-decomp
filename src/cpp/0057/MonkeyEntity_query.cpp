#include "game/entity/MonkeyEntity.h"
#include "mmi.h"

extern s128 D_00707E90;

extern "C" void *MonkeyEntity_query(MonkeyEntity *self, s128 interface) {
    void *part = &self->partMethods;
    if (!self->body || !EQ128(interface, D_00707E90)) {
        part = 0;
    }
    return part;
}
