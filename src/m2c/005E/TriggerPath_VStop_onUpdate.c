#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_findByName();
M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
void Timer_set(void *, f32);
M2C_UNK PathMotion_getStartTrigger();
void **operator_new(s32);
extern M2C_UNK VMove_vtable;
extern s128 D_0071A0A0; /* "Trigger" */
extern M2C_UNK D_0071A278;

/* Keeps the object still until the trigger of the named object is on, then lets it move along the path. */
void TriggerPath_VStop_onUpdate(void *arg0) {
    s128 buf[2];
    Entity *v;
    TriggerPart *r;
    void **obj;

    PathMotion_getStartTrigger(buf, M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14));
    v = entities_findByName(buf);
    if (v != NULL) {
        r = v->vtable->query(v, D_0071A0A0);
        if (r != NULL && r->on != 0) {
            obj = operator_new(0x50);
            Octaword_fromText(buf, &D_0071A278);
            EntityState_construct_base(obj, buf);
            *obj = &VMove_vtable;
            Timer_set((u8 *)obj + 0x40, 0.0f);
            EntityState_changeTo(arg0, obj);
        }
    }
}
