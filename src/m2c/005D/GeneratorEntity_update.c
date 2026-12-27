#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"
#include "game/entity/GeneratorEntity.h"

typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find(const Key *);
void Octaword_fromText(void *, const void *);
void InfTransmitter_setMonkey();
void Timer_advance(f32 *, f32);
void GeneratorEntity_generate(void *);
extern s128 D_00718730; /* "Trigger" */
extern s128 D_00718740; /* "InfTransmitter" */
extern s32 D_00718750;

void GeneratorEntity_update(GeneratorEntity *self) {
    s128 sp[2];
    InfTransmitterPart *transmitter;
    s32 var_t5;
    Entity *entity;
    TriggerPart *trigger;

    Timer_advance(&self->time, 1.0f);
    if (self->settings.atOnce != 0) {
        GeneratorEntity_generate(self);
    } else {
        entity = (Entity *)entities_find(&self->settings.trigger);
        if (entity != NULL) {
            trigger = entity->vtable->query(entity, D_00718730);
            if ((trigger != NULL) && (trigger->on != 0)) {
                GeneratorEntity_generate(self);
            }
            Octaword_fromText(sp, &D_00718750);
            var_t5 = 0;
            if (sameName(*(s128 *)&self->settings.kind, sp[0])) {
                var_t5 = sameName(*(s128 *)((u8 *)&self->settings.kind + 16), sp[1]) != 0;
            }
            if (var_t5 & 0xFF) {
                transmitter = entity->vtable->query(entity, D_00718740);
                if (transmitter != 0) {
                    InfTransmitter_setMonkey(transmitter, &self->settings.monkey, 0);
                }
            }
        }
    }
}
