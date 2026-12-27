/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "game/enemies/ShieldRobot.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 ShieldRobot_ImpactReceiver_vtable[];
void Puppet_visitEvents(void *, const Callback &);
}

/* Visits the robot's motion events during interaction so that impact marks can trigger hits. */
extern "C" s32 ShieldRobot_interact(ShieldRobot *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = ShieldRobot_ImpactReceiver_vtable;
    Puppet_visitEvents(self->model, callback);
    return 0;
}
