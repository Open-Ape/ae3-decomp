#include "common.h"
#include "game/entity/parts.h"

struct Scene {
    u8 pad[0x90];
    Entity *node;
};

struct Obj {
    u8 pad[4];
    Scene *scene;
};

extern u128 D_0071AD70; /* The hanger or rope on which the player hangs, 0 if there is none or if its trigger went off. */
/* "Trigger" */

extern "C" Entity *PlayerGrip_getActiveTarget(Obj *o)
{
    Entity *n = o->scene->node;
    TriggerPart *trigger;

    if (n == 0)
        return 0;
    trigger = (TriggerPart *)n->query(D_0071AD70);
    if (trigger == 0 || !trigger->on)
        return 0;
    return o->scene->node;
}
