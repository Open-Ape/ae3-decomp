#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find(const Key *);
s32 PathMotion_moveToTime(s32, f32);
f32 PathMotion_getLength();
void *PathMotion_getDriver();
f32 PathMotion_getSpeed();
extern s128 D_0071A0A0; /* "Trigger" */

void BoatPathBehavior_onUpdate(void *arg0) {
    u8 sp[0x20];
    Entity *entity;
    TriggerPart *trigger;

    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + (M2C_FIELD(arg0, f32 *, 0x44) * PathMotion_getSpeed(M2C_FIELD(arg0, s32 *, 0x14)) * 0.03333333f));
    PathMotion_getDriver(sp, M2C_FIELD(arg0, s32 *, 0x14));
    entity = (Entity *)entities_find((const Key *)sp);
    if (entity != NULL) {
        trigger = entity->vtable->query(entity, D_0071A0A0);
        if (trigger != NULL) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) trigger->value;
        }
    }
    if (PathMotion_getLength(M2C_FIELD(arg0, s32 *, 0x14)) < M2C_FIELD(arg0, f32 *, 0x40)) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - PathMotion_getLength(M2C_FIELD(arg0, s32 *, 0x14)));
    }
    {
        s32 obj = M2C_FIELD(arg0, s32 *, 0x14);
        PathMotion_moveToTime(obj, M2C_FIELD(arg0, f32 *, 0x40));
    }
}
