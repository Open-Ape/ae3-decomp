#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_find();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00707740; /* "Trigger" */

void trigger_set(void *arg0) {
    TriggerPart *trigger;
    Entity *entity;

    entity = entities_find(arg0);
    if (entity != NULL) {
        trigger = entity->vtable->query(entity, D_00707740);
        if (trigger != NULL) {
            trigger->vtable->set(trigger, 1);
        }
    }
}
