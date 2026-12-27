#include "common.h"
#include "game/enemies/Elephant.h"

struct Obj_1B8038;
typedef s32 (*Fn_1B8038)(Obj_1B8038 *, void *, void *);
typedef s32 (*Fn2_1B8038)(Obj_1B8038 *, void *);
struct Obj_1B8038 {
    Fn_1B8038 *vt;
};
struct Msg_1B8038 {
    void *arg;
    Obj_1B8038 *target;
};
struct Slot_1B8038 {
    Obj_1B8038 *obj;
    u8 pad[8];
};
extern "C" const u8 Elephant_ImpactReceiver_vtable[];
struct Cb_1B8038 {
    const void *vt;
    Elephant *self;
};

extern "C" void Puppet_visitEvents(void *, Cb_1B8038 *);

/* Runs the current interaction, checks the motion for impacts, then passes the interaction to the gun and both rider
 * slots. */
extern "C" s32 Elephant_interact(Elephant *self, Msg_1B8038 *msg)
{
    s32 i;
    msg->target->vt[5](msg->target, msg, msg->arg);

    const void *table = Elephant_ImpactReceiver_vtable;
    void *receiver = self->body;
    Cb_1B8038 cb;
    /* matching device: write both callback fields before moving its address to a1. */
    asm("sw %2,%0\n\tsw %3,%1"
        : "=m"(cb.self), "=m"(cb.vt) : "r"(self), "r"(table) : "a1");
    Puppet_visitEvents(receiver, &cb);

    ((Fn2_1B8038)((Obj_1B8038 *)self->action)->vt[24])((Obj_1B8038 *)self->action, (Obj_1B8038 **)&self->action);
    for (i = 0; i < 2; i++) {
        Slot_1B8038 *slot = &((Slot_1B8038 *)self->extra)[i];
        ((Fn2_1B8038)slot->obj->vt[14])(slot->obj, slot);
    }
    return 0;
}
