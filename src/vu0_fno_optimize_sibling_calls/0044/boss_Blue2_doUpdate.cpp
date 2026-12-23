/* matching device: -mvu0-use-vf1-vf31 enables the camera vector arithmetic on VU0. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: read the VU0 constant register. */
register Vec unit asm("vf0");

/* matching device: pack each pair of scalar words before combining the halves. */
static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)(u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Inferred from the state dispatch, the smoothed target and the timer test. */
struct boss_Blue2 {
    u8 pad[0x58];
    s32 state;
    u8 gap5C[0x14];
    f32 hold;
    u8 gap74[0x6C];
    void *model;
    u8 gapE4[0x3C];
    f32 step;
    u8 gap124[4];
    u8 path[4], motion[4];
    Vec target;
    void *other;
    u8 gap144[4];
    f32 timer;
    u8 gap14C[0x64];
    u8 gauge[0x2C0];
    f32 limit;
    u8 gap474[0x64C];
    u8 shake[0x44];
    f32 value;
    u8 gapB08[4];
    f32 maximum;
    u8 gapB10[0x2A0];
    u8 pathTimer[4], motionTimer[4];

    bool Held() const { return hold > 0.0f; }
};

extern "C" {
void func_001043E8(boss_Blue2 *, s32, u8);
Vec func_00108830();
void func_0010A474(void *, void *);
void func_0010ACF0(void *, f32);
void func_0010B244(void *, void *);
void func_0010E974(void *);
void func_002464D0(void *);
void func_00278550(void *);
void func_0044B010(boss_Blue2 *);
void func_0044B4C8(boss_Blue2 *);
void func_0044B778(boss_Blue2 *);
void func_0044B894(boss_Blue2 *);
void func_0044BA18(boss_Blue2 *);
void func_0044BBC0(boss_Blue2 *);

void boss_Blue2_doUpdate(boss_Blue2 *p)
{
    if (!p->Held() && p->other)
        func_0010E974(p->other);
    func_0010A474(p->motionTimer, p->motion);
    switch (p->state) {
    case 0: break;
    case 1: func_0044B010(p); break;
    case 2: func_0044B4C8(p); break;
    case 3: func_0044B778(p); break;
    case 4: func_0044B894(p); break;
    case 5: func_0044BA18(p); break;
    case 6: func_0044BBC0(p); break;
    }

    Vec goal = func_00108830();
    Vec offset = Pack(0.0f, 5.0f, 0.0f, 0.0f);
    goal = __builtin_mips5900_vadd(15, goal, offset, goal);
    Vec delta = __builtin_mips5900_vsub(15, goal, p->target, goal);
    delta = __builtin_mips5900_vmulf(15, delta, p->step, delta);
    delta = __builtin_mips5900_vmulf(15, delta, 4.0f, delta);
    p->target = __builtin_mips5900_vadd(15, p->target, delta, delta);
    goal = __builtin_mips5900_vsub(15, goal, p->target, goal);
    Vec rest = Normalize(goal);
    rest = __builtin_mips5900_vmulf(15, rest, p->step, rest);
    rest = __builtin_mips5900_vmulf(15, rest, 20.0f, rest);
    p->target = __builtin_mips5900_vadd(15, p->target, rest, rest);

    func_0010B244(p->pathTimer, p->path);
    func_002464D0(p->shake);
    func_0010ACF0(p->gauge, p->value / p->maximum);
    if (p->model && p->state != 4)
        func_00278550(p->model);
    p->timer += p->step;
    if (p->limit <= p->timer && p->state == 3)
        func_001043E8(p, 6, 1);
}
}
