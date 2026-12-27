#include "game/entity/TrapSingleEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* The four word lanes of a and b are equal. */
static inline bool equal(s128 a, s128 b)
{
    u64 packed = equalWords(a, b);
    /* matching device: keep the inverted mask in t7 so that the zero test stays separate from the branch. */
    register u64 difference asm("t7");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(packed));
    register u64 wide asm("t7") = difference == 0;
    /* matching device: read the answer from t7 as it is; a conversion to s32 would cost an instruction. */
    register s32 flag asm("t7");
    return flag;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &b) const { return equal(lo, b.lo) && equal(hi, b.hi); }
};

extern "C" {
extern const Name D_00719560; /* test_kuzume_a */
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
const Name *stage_getAreaName();
void TrapSingleEntity_testSound(TrapSingleEntity *);
void TrapSingleEntity_followDemo(TrapSingleEntity *);
void snapPlayer_updateReady();
void seEntityHolders_update();
void testObjects_createInFujitaArea();

/* Per-frame update. The sound test of TrapSingleEntity_testSound runs only in the stage named test_kuzume_a. */
void TrapSingleEntity_update(TrapSingleEntity *self)
{
    ++self->frames;
    Timer_advance(&self->clock, 1.0f);
    self->time = Timer_get(&self->clock);
    Name stage, test;
    stage = *stage_getAreaName();
    test = D_00719560;
    if (stage == test)
        TrapSingleEntity_testSound(self);
    TrapSingleEntity_followDemo(self);
    snapPlayer_updateReady();
    seEntityHolders_update();
    testObjects_createInFujitaArea();
}
}
