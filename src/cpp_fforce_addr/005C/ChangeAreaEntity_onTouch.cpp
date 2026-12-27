/* matching device: -fforce-addr keeps the address of the key in a0 before the empty test. */
#include "game/entity/ChangeAreaEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

struct Name {
    s128 lo, hi;
    Name() : lo(0), hi(0) {}
};

extern "C" {
extern s128 D_00717360; /* "Trigger" */
s32 entity_existsAndIsPlayer(void *);
Entity *entities_findByName(const simd::Octaword *);
void stageFiles_preload(const simd::Octaword *);
void flags_setInStage(void *, s32);
void stageCommand_clearStage(s32);
void stageCommand_changeArea(const simd::Octaword *, const simd::Octaword *);
}

/* matching device: "same" is an extra input of the low test, so its clear stays in the delay slot. The memory
   operand keeps the test behind the first store of the empty name. */
static inline bool isNamed(ChangeAreaEntity *self, const Name &empty)
{
    s128 eq = m2c_ee_pceqw(self->untilTrigger.lo, empty.lo);
    u64 packed;
    s32 same, low;
    asm("ppach %0,$0,%2" : "=r"(packed), "=r"(same) : "r"(eq));
    u64 inv = ~packed;
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "m"(empty.lo), "r"(same));
    same = 0;
    if (low)
        same = sameName(self->untilTrigger.hi, empty.hi) != 0;
    return same ^ 1;
}

/* Shape 1 leaves the area and shape 2 prepares the next one, unless the trigger with the name untilTrigger is still off. */
extern "C" void ChangeAreaEntity_onTouch(ChangeAreaEntity *self, Entity *actor, s32 otherShape, s32 shape)
{
    if (entity_existsAndIsPlayer(actor)) {
        self->touched = 1;
        if (isNamed(self, Name())) {
            if (!((TriggerPart *)entities_findByName(&self->untilTrigger)->query(D_00717360))->on)
                return;
        }
        switch (shape) {
        case 1:
            self->leaving = 1;
            flags_setInStage(&self->name, 1);
            if (self->forceClear)
                stageCommand_clearStage(0);
            else
                stageCommand_changeArea(&self->nextArea, &self->nextSpawn);
            break;
        case 2:
            if (!self->preloading) {
                self->preloading = 1;
                stageFiles_preload(&self->nextArea);
            }
            break;
        }
    }
}
