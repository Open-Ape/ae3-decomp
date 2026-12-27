/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 enemy_MonkeyRobot_ImpactReceiver_vtable[];
void Puppet_visitEvents(void *, const Callback &);
}

/* Visits the robot puppet's motion events with its impact receiver during interaction. */
extern "C" s32 enemy_MonkeyRobot_interact(enemy_MonkeyRobot *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = enemy_MonkeyRobot_ImpactReceiver_vtable;
    Puppet_visitEvents(self->model, callback);
    return 0;
}
