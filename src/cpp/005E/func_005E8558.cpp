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

/* Field names are inferred from the per-frame counter and the timer calls. */
struct Self {
    u8 pad[0x58];
    s32 frame;
    f32 clock;
    f32 time;
};

extern "C" {
extern const Name D_00719560; /* test_kuzume_a */
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
const Name *func_00207F78();
void func_005E88C4(Self *);
void func_005E8A30(Self *);
void func_003832C8();
void func_003751A8();
void func_00382A6C();

/* Per-frame update. The sound test of func_005E88C4 runs only in the stage named test_kuzume_a. */
void func_005E8558(Self *self)
{
    ++self->frame;
    func_0037A738(&self->clock, 1.0f);
    self->time = func_0037A6E4(&self->clock);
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
