#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 length(Vec v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return __builtin_sqrtf(x);
}

struct Actor {
    u8 pad[0x5C];
    s32 state;
    u8 gap60[0x90];
    s128 position;
    u8 gap100[0x484];
    f32 rage;
    u8 gap588[0xFC];
    f32 health;
    u8 gap688[4];
    f32 maximum;
};

struct States { s32 next[8]; };

extern "C" {
/* The next state for each choice: 3, 4, 7, 5, 12, 9, 8, 11. */
extern const States D_006BF6C0;
s32 func_00112CC4();
s128 func_00108830();
/* matching device: the definition returns nothing; here its call result is passed on. */
s32 func_00106668(s128, s128, s32);
s32 func_001058B4(s32);
s32 func_001058DC(const char *);
f32 func_001062DC(s128);
f32 func_0010B0D4(s32, s32);

static inline bool strayed(Actor *p)
{
    bool result = false;
    Vec home = (Vec)pack(0.0f, 0.0f, 110.0f, 0.0f);
    Vec delta = __builtin_mips5900_vsub(15, home, (Vec)p->position, home);
#ifdef VERSION_SCPS_15096
    if (length(delta) > 10.0f) {
        if (func_00112CC4() != 2)
            /* matching device: the empty barrier preserves the branch-likely that sets the flag. */
            asm("");
        else
            result = true;
    }
#else
    if (length(delta) > 10.0f && func_00112CC4() == 2) {
        if (p->state == 11)
            /* matching device: the empty barrier preserves the branch-likely that sets the flag. */
            asm("");
        else
            result = true;
    }
#endif
    return result;
}

static inline bool alone(Actor *p)
{
    bool result = false;
    s128 position = func_00108830();
    if (length((Vec)position) > 100.0f && func_001062DC(p->position) < 100.0f) {
        if (func_00112CC4() == 2)
            /* matching device: the empty barrier preserves the branch-likely that sets the flag. */
            asm("");
        else
            result = true;
    }
    return result;
}

s32 func_0047439C(Actor *p, const char *name)
{
    if (strayed(p))
        return 11;
    s32 index;
    if (!name)
        index = func_001058B4(func_00106668(p->position, func_00108830(), 0));
    else
        index = func_001058DC(name);
    if (alone(p))
        return 11;
    if (func_0010B0D4(0, func_00112CC4()) <= p->rage && (func_00112CC4() != 2 || p->health / p->maximum > 0.4f)) {
        p->rage = 0.0f;
        return 5;
    }
    States states = D_006BF6C0;
    return states.next[index];
}
}
