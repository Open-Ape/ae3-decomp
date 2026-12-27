#include "game/entity/ForceEntity.h"
#include "m2c_ee_packed.h"

typedef ForceEntityFlake Flake;
struct Matrix { s128 row[4]; };

extern "C" {
void collision_addBox(s32, s128, Matrix *, s128, ForceEntity *, s32);
void EntityStateMachine_preDraw(void *);
void list_clear_ForceTouch(void *);
void vector_destroyRange_ForceFlake(Flake *, Flake *, s32);
Flake *vector_copy_ForceFlake(Flake *, Flake *, Flake *, s32);
}

/* matching device: count flakes of 32 bytes from the byte span before scaling the pointer decrement. */
static inline void Clear(ForceEntity *self, Flake *first, Flake *last)
{
    Flake *tail = vector_copy_ForceFlake(last, self->flakesEnd, first, 0);
    s32 count = (s32)((u8 *)last - (u8 *)first) >> 5;
    vector_destroyRange_ForceFlake(tail, self->flakesEnd, 0);
    self->flakesEnd -= count;
}

/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */
extern "C" void ForceEntity_preDraw(ForceEntity *self)
{
    ++self->frames;
    list_clear_ForceTouch(&self->touched);
    Clear(self, self->flakes, self->flakesEnd);
    s32 i = 0;
    ForceEntitySegment **it = self->segments;
    ForceEntitySegment **cursor = it;
    while (it != self->segmentsEnd) {
        ForceEntitySegment *segment = *it;
        /* matching device: pack the scale components with ppacw. */
        f32 x = segment->width;
        f32 y = segment->height;
        s128 xy = m2c_ee_ppacw_bits(y, x);
        s128 zw = m2c_ee_ppacw_bits(1.0f, segment->length * segment->lengthScale);
        s128 size = m2c_ee_ppacw(zw, xy);
        collision_addBox(1, segment->center, (Matrix *)segment->axes, size, self, self->firstShape + i);
        ++i;
        /* matching device: preserve the iterator on the stack across the matrix call. */
        __asm__("" : "+m"(cursor));
        it = ++cursor;
    }
    EntityStateMachine_preDraw(self->states);
}
