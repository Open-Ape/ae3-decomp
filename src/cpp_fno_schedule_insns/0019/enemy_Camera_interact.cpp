/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "game/enemies/enemy_Camera.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 enemy_Camera_ImpactReceiver_vtable[];
void Puppet_visitEvents(void *, const Callback &);
}

/* Visits the puppet's motion events with the camera's impact receiver during the interaction pass. */
extern "C" s32 enemy_Camera_interact(enemy_Camera *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = enemy_Camera_ImpactReceiver_vtable;
    Puppet_visitEvents(self->body, callback);
    return 0;
}
