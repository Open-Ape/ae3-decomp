/* The three buffer ranges and object fields are inferred from their uses. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/RangeCameraEntity.h"

int getPlayer(void);
void collision_addBox(s32, s128, s32, s128, s32, s32);
typedef struct { s128 r[4]; } Matrix;
/* matching device: pass the quaternion as its raw quadword to keep the load after the guard. */
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void EntityStateMachine_preDraw(void **);
void EntityTransform_drawBox(void *, s128, u8);
u8 EntitySwitches_isSensorOn(void **);
void EntitySwitches_takeMessages(void *);
void Matrix_construct(void *);
_Bool RangeCameraEntity_isPlayerNotRiding(void *);
void *memmove(void *, const void *, u32);

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = EE_ppacw(y, x);
    s128 zw = EE_ppacw(w, z);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

void RangeCameraEntity_preDraw(RangeCameraEntity *self)
{
    u8 scratch[0x80] __attribute__((aligned(16)));
    s128 color;
    s128 rotation;
    s128 identity;
    s32 firstEnd;
    s32 thirdEnd;
    s32 firstBegin;
    s32 secondEnd;
    void *state;
    s32 secondBegin;
    s32 thirdBegin;
    s32 empty;
    void *target;

    state = &self->f10E8;
    EntitySwitches_takeMessages(state);
    if (self->playerKnown == 0) {
        self->playerPosition = (s128) M2C_FIELD(getPlayer(), s128 *, 0x30);
        identity = MakeVector(0.0f, 0.0f, 0.0f, 1.0f);
        self->f1090 = identity;
        self->playerKnown = 1U;
    }
    if (self->hasParts == 0) {
        EntityStateMachine_preDraw(self->states);
    }
    rotation = self->rangeRotation;
    Matrix_construct(&M2C_FIELD(scratch, M2C_UNK *, 0x40));
    Matrix *m = Matrix_fromQuaternion((Matrix *)(scratch + 0x40), rotation);
    /* matching device: copy the returned matrix one quadword at a time. */
    ((Matrix *)scratch)->r[0] = m->r[0];
    ((Matrix *)scratch)->r[1] = m->r[1];
    ((Matrix *)scratch)->r[2] = m->r[2];
    ((Matrix *)scratch)->r[3] = m->r[3];
    if (self->hasParts == 0) {
        /* matching device: compare the two halves of the key with the EE helper. */
        empty = 0;
        if (emptyName(*(s128 *)&self->settings.range)) {
            /* matching device: check the high half with the same MMI zero test. */
            empty = emptyName(*(s128 *)((u8 *)&self->settings.range + 16)) != 0;
        }
        if (((empty ^ 1) != 0) && (self->enabled != 0) && (EntitySwitches_isSensorOn(state) != 0) && (RangeCameraEntity_isPlayerNotRiding(self) != 0)) {
            collision_addBox(1, self->rangePosition, (s32)scratch, self->rangeSize, (s32)self, 0);
        }
    }
    if (self->hasParts == 1) {
        EntityStateMachine_preDraw(self->partStates);
    }
    firstBegin = (s32)self->touchesBegin;
    firstEnd = (s32)self->touchesEnd;
    self->wanted = 0;
    memmove((void *)firstBegin, (const void *)firstEnd, 0);
    secondBegin = (s32)self->leavesBegin;
    secondEnd = (s32)self->leavesEnd;
    *(s32 *)&self->touchesEnd = (s32) ((s32)self->touchesEnd - (((s32) (firstEnd - firstBegin) >> 2) * 4));
    memmove((void *)secondBegin, (const void *)secondEnd, 0);
    thirdBegin = (s32)self->othersBegin;
    thirdEnd = (s32)self->othersEnd;
    *(s32 *)&self->leavesEnd = (s32) ((s32)self->leavesEnd - (((s32) (secondEnd - secondBegin) >> 2) * 4));
    memmove((void *)thirdBegin, (const void *)thirdEnd, 0);
    target = self->target;
    M2C_FIELD(self->camera, void **, 0x8C) = target;
    M2C_FIELD(target, s128 *, 0x10) = (s128) self->targetTransform.position;
    M2C_FIELD(target, s128 *, 0x20) = (s128) self->targetTransform.rotation;
    *(s32 *)&self->othersEnd = (s32) ((s32)self->othersEnd - (((s32) (thirdEnd - thirdBegin) >> 2) * 4));
    M2C_FIELD(target, s128 *, 0x30) = (s128) self->targetTransform.scale;
    color = MakeVector(1.0f, 1.0f, 0.0f, 1.0f);
    M2C_FIELD(self, _Bool *, 0xF78) = M2C_FIELD(self, _Bool *, 0xF88);
    M2C_FIELD(target, s128 *, 0x40) = (s128) self->targetTransform.matrix[0];
    M2C_FIELD(target, s128 *, 0x50) = (s128) self->targetTransform.matrix[1];
    M2C_FIELD(target, s128 *, 0x60) = (s128) self->targetTransform.matrix[2];
    M2C_FIELD(target, s128 *, 0x70) = (s128) self->targetTransform.matrix[3];
    EntityTransform_drawBox(&self->targetTransform.position, color, 0);
}
