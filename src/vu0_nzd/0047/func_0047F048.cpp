#include "common.h"

/* matching device: enable VU0 arithmetic and omit the division trap for a constant divisor. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy;
    s128 zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline s32 clampIndex(s32 x)
{
    s32 lo, hi;
    /* matching device: extract the signed low word after each packed clamp. */
    asm("pmaxw %0,%1,%2" : "=r"(lo) : "r"(x), "r"(0));
    asm("sll %0,%1,0" : "=r"(lo) : "r"(lo));
    asm("pminw %0,%1,%2" : "=r"(hi) : "r"(lo), "0"(5));
    asm("sll %0,%1,0" : "=r"(hi) : "r"(hi));
    return hi;
}

struct Name { s128 parts[2]; };
/* Inferred from the state dispatch and the position interpolation. */
struct Motion {
    s128 position;
    f32 duration;
    u8 gap[12];
    s128 target;
    Vec velocity;
};
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 limit;
    u8 gap79[0x77];
    s128 position;
    u8 gap100[0x24];
    u8 leaving;
    u8 gap125[3];
    s32 count;
    u8 gap12C[0xE4];
    u8 first[0x80], second[0x90];
    Motion motion;
};
extern "C" {
extern const char D_006C0EB8[], D_006C0EC0[];
extern u8 D_00698E48[];
extern f32 D_00649918, D_006310B8;
extern s32 D_0072C740;
void func_0010CD14(void *);
void func_00104470(Actor *, s32);
void func_00104434(Actor *, s32);
Name Octaword_fromText(const char *);
void ShockWaveEntity_create(const Name &, const char *, s128, Actor *);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_0010B0D4(s32, s32);
f32 func_0036F548(void *, f32, f32);
void func_00207650(s32, s128, s128, s32, s32, s32, f32);
void Entity_kill(Actor *);
}

static inline void moveTo(Actor *p, s128 from, s128 target, f32 duration, f32 rate)
{
    p->motion.target = target;
    p->motion.duration = duration;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)from, (Vec)target);
    p->motion.velocity = __builtin_mips5900_vmulf(15, delta, rate, delta);
}

static inline void emit(s32 id)
{
    func_00207650(1, pack(0, 0, 0, 0), pack(0, 1, 0, 0), id, 1, 0, 0.0f);
}

extern "C" void func_0047F048(Actor *p)
{
    s128 start = pack(0, -200, -220, 0);
    s128 raised = pack(0, 100, -220, 0);
    s128 top = pack(0, 100, 0, 0);
    s128 origin = pack(0, 0, 0, 0);
    s32 state = -1;
    if (!p->limit && !(p->timer > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        p->motion.position = start;
        moveTo(p, start, raised, 1.5f, 0.66666663f);
        func_0010CD14(p->first);
        func_00104470(p, 1);
        p->timer = 1.5f;
        D_0072C740 = p->count;
        break;
    case -1:
        p->position = p->motion.position;
        break;
    case 1:
        func_00104470(p, 1);
        moveTo(p, p->motion.position, top, 1.0f, 1.0f);
        func_0010CD14(p->first);
        p->timer = D_006310B8;
        break;
    case 2:
        func_00104470(p, 1);
        moveTo(p, p->motion.position, origin, 0.2f, 4.9999995f);
        func_0010CD14(p->first);
        p->timer = 0.2f;
        break;
    case 3:
        if (--D_0072C740 >= 0) {
            func_00104434(p, 2);
            ShockWaveEntity_create(Octaword_fromText(D_006C0EB8), D_006C0EC0, pack(0, 0, 0, 0), p);
            func_0020C0F8(8, 8, 0.5f, 0);
            moveTo(p, p->motion.position, top, 1.2f, 0.83333325f);
            func_0010CD14(p->second);
            p->timer = 1.2f;
        }
        if (D_0072C740 == 0) {
            f32 chance = func_0010B0D4(0, clampIndex((s32)D_00649918 / 20));
            if (func_0036F548(D_00698E48, 0, 1) < chance)
                emit(4);
            else
                emit(11);
            func_00104434(p, 4);
            p->timer = 1.0f;
        }
        break;
    case 4:
        func_00104470(p, 1);
        moveTo(p, p->motion.position, raised, 1.0f, 1.0f);
        func_0010CD14(p->first);
        p->timer = 1.0f;
        break;
    case 5:
        p->leaving = 1;
        func_00104470(p, 1);
        moveTo(p, p->motion.position, start, 2.0f, 0.5f);
        func_0010CD14(p->first);
        p->timer = 4.0f;
        break;
    case 6:
        Entity_kill(p);
        break;
    }
}
