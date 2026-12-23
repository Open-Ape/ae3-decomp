#include "game/entity/TrapSingleEntity.h"
#include "m2c_ee_packed.h"

/* The four word lanes of a and b are equal. */
static inline bool equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    /* matching device: keep the inverted mask in t7 so that the zero test stays separate from the branch. */
    register s32 flag asm("t7");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(flag) : "r"(packed));
    flag = !flag;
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
const Name *func_00207F78();
void func_005E88C4(TrapSingleEntity *);
void func_005E8A30(TrapSingleEntity *);
void func_003832C8();
void func_003751A8();
void func_00382A6C();

/* Per-frame update. The sound test of func_005E88C4 runs only in the stage named test_kuzume_a. */
void TrapSingleEntity_update(TrapSingleEntity *self)
{
    ++self->frames;
    Timer_advance(&self->clock, 1.0f);
    self->time = Timer_get(&self->clock);
    Name stage, test;
    stage = *func_00207F78();
    test = D_00719560;
    if (stage == test)
        func_005E88C4(self);
    func_005E8A30(self);
    func_003832C8();
    func_003751A8();
    func_00382A6C();
}
}
