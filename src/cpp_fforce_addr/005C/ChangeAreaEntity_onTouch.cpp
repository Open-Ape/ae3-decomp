/* matching device: -fforce-addr keeps the address of the key in a0 before the empty test. */
#include "game/entity/ChangeAreaEntity.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    Name() : lo(0), hi(0) {}
};
struct Part {
    s32 unk0;
    u8 enabled;
};

extern "C" {
extern s128 D_00717360;
s32 func_0037A8AC(void *);
Entity *entities_find_0020B150(const simd::Octaword *);
void func_00255A4C(const simd::Octaword *);
void func_00385368(void *, s32);
void func_00208470(s32);
void func_002082CC(const simd::Octaword *, const simd::Octaword *);
}

static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce four comparison lanes to one flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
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
        same = equal(self->untilTrigger.hi, empty.hi) != 0;
    return same ^ 1;
}

/* Shape 1 leaves the area and shape 2 prepares the next one, unless the trigger with the name untilTrigger is still off. */
extern "C" void ChangeAreaEntity_onTouch(ChangeAreaEntity *self, Entity *actor, s32 otherShape, s32 shape)
{
    if (func_0037A8AC(actor)) {
        self->touched = 1;
        if (isNamed(self, Name())) {
            if (!((Part *)entities_find_0020B150(&self->untilTrigger)->query(D_00717360))->enabled)
                return;
        }
        switch (shape) {
        case 1:
            self->leaving = 1;
            func_00385368(&self->name, 1);
            if (self->forceClear)
                func_00208470(0);
            else
                func_002082CC(&self->nextArea, &self->nextSpawn);
            break;
        case 2:
            if (!self->preloading) {
                self->preloading = 1;
                func_00255A4C(&self->nextArea);
            }
            break;
        }
    }
}
