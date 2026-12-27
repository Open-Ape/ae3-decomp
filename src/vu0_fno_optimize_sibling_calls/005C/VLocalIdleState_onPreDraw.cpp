#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Fields inferred from the distance check and the two dispatch paths. */
struct Actor {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x540 - 0x40];
    s32 id;
    u8 pad544[0x5C4 - 0x544];
    u8 flag5C4;
    u8 pad5C5[0x694 - 0x5C5];
    u8 flag694;
    u8 pad695[0x9EC - 0x695];
    u8 state[0xA78 - 0x9EC];
    u8 flagA78;
    u8 padA79[3];
    f32 range;
};

struct VLocalIdleState {
    u8 pad0[0x14];
    Actor *actor;
    u8 pad18[0x40 - 0x18];
    u8 data[1];
};

extern "C" {
u8 stage_isSnakeGame(void);
s32 ModelCollision_submit(void *, Actor *);
void *Model_getShapes(s32);
void *Model_getCollision(s32);
s32 SensorSet_submit(void *, Actor *, s32, s32);
void SensorSet_draw(void *, s32);
u32 EntityOwnedEffectList_draw(void *);
s32 isDebugDisplayOn(void);
Vec getPlayerPosition(void);
u8 EntitySwitches_isSensorOn(void *);
u8 EntitySwitches_isCollisionOn(void *);
f32 Vector_dot(Vec, Vec);
}

/* matching device: return the range comparison as a bool before testing the flags. */
static inline bool InRange(Actor *actor)
{
    Vec pos = getPlayerPosition();
    Vec d = __builtin_mips5900_vsub(15, pos, actor->position, pos);
    return __builtin_sqrtf(Vector_dot(d, d)) < actor->range;
}

/* matching device: -fno-optimize-sibling-calls keeps the final dispatch in the common frame. */
extern "C" void VLocalIdleState_onPreDraw(VLocalIdleState *self)
{
    u8 force = stage_isSnakeGame();
    bool sent = false;
    if (!InRange(self->actor))
        return;

    Actor *actor = self->actor;
    u8 enabled = actor->flagA78 ? 1 : actor->flag694;
    if (!enabled && !force)
        return;
    if (!actor->flag5C4 || force) {
        if (EntitySwitches_isSensorOn(actor->state) || force) {
            Actor *target = self->actor;
            sent = true;
            SensorSet_submit(Model_getShapes(target->id), target, -1, 0);
        }
        if (EntitySwitches_isCollisionOn(self->actor->state) || force) {
            Actor *target = self->actor;
            ModelCollision_submit(Model_getCollision(target->id), target);
        }
    }
    EntityOwnedEffectList_draw(self->data);
    if (isDebugDisplayOn() && (sent || force))
        SensorSet_draw(Model_getShapes(self->actor->id), -1);
}
