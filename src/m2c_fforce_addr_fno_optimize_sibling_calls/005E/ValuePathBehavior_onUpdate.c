#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_findByName(const Key *);
void PathMotion_setGivenTime(void *, f32);
f32 PathMotion_getGivenTime(void *);
void PathMotion_moveToTime(void *, f32);
extern s128 D_0071A280; /* "ValueIfc" */

/* matching device: extract the low word of the packed vector in a GPR. */
static inline f32 GetX(s128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(v));
    return f;
}

/* Reads the value of the named object as time in seconds and moves along the path to that time. */
/* matching device: force address calculation and retain the final call frame. */
void ValuePathBehavior_onUpdate(void *arg0) {
    s32 var_t7;
    Entity *entity;
    void *temp_t6;
    ValuePart *value2;

    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    var_t7 = 0 & 0xFF;
    if (emptyName(M2C_FIELD(temp_t6, s128 *, 0x10))) {
        var_t7 = (emptyName(M2C_FIELD(temp_t6, s128 *, 0x20)) != 0) & 0xFF;
    }
    if ((u8)var_t7 == 0) {
        entity = (Entity *)entities_findByName(temp_t6 + 0x10);
        if (entity != NULL) {
            value2 = entity->vtable->query(entity, D_0071A280);
            if (value2 != NULL) {
                PathMotion_setGivenTime(M2C_FIELD(arg0, void **, 0x14), GetX(value2->value));
                PathMotion_moveToTime(M2C_FIELD(arg0, void **, 0x14), PathMotion_getGivenTime(M2C_FIELD(arg0, void **, 0x14)));
            }
        }
    }
}
