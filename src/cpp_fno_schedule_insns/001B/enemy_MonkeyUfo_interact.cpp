/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 enemy_MonkeyUfo_ImpactReceiver_vtable[];
void Puppet_visitEvents(void *, const Callback &);
}

/* Visits UFO motion events with the impact receiver during interaction. */
extern "C" s32 enemy_MonkeyUfo_interact(enemy_MonkeyUfo *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = enemy_MonkeyUfo_ImpactReceiver_vtable;
    Puppet_visitEvents(self->model, callback);
    return 0;
}
