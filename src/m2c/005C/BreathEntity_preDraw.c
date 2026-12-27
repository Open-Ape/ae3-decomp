#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BreathEntity.h"

/* The lookup reads a two-quadword key constructed in the caller's stack frame. */
typedef struct { s128 a, b; } Name;
extern Name D_00716710, D_00716730;
s32 Model_setMatrix(void *, void *);
void EntityOwnedEffectList_preDraw(void *);
s32 MessagePipe_take(void *, const Name *);

void BreathEntity_preDraw(BreathEntity *self)
{
    Name key;
    Model_setMatrix(self->model, &self->modelMatrix[0]);
    M2C_FIELD(self, u8 *, 0x5C) = M2C_FIELD(self, u8 *, 0x6C);
    EntityOwnedEffectList_preDraw(&self->states[0]);
    if (!self->moves) {
        s128 hi = D_00716710.b;
        /* matching device: hold the low half in t7 during the first key copy. */
        register s128 lo asm("t7") = D_00716710.a;
        /* matching device: bind the low half before storing the key. */
        __asm__("" : "+r"(lo));
        key.b = hi;
        key.a = lo;
        if (MessagePipe_take(&self->messages[0], &key))
            self->moves = 1;
    } else {
        key = D_00716730;
        if (MessagePipe_take(&self->messages[0], &key))
            self->moves = 0;
    }
}
